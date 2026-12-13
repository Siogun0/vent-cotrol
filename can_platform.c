#include "esp_twai.h"
#include "can_platform.h"
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/queue.h>
#include <esp_log.h>
#include <esp_err.h>

#define CAN_DLC_FROM_MAILBOX    0xFF
#define CAN_ID_FROM_MAILBOX     0xFFFFFFFF

static virtual_mailbox_t DRAM_ATTR virt_mbx[CAN_BUS_MAX][VIRT_MBX_MAX] = {0};
static twai_node_handle_t DRAM_ATTR node_hdl[CAN_BUS_MAX] = {NULL};

// Защищает данные виртуальных mailbox между RX-задачей и приложением.
static portMUX_TYPE can_mux = portMUX_INITIALIZER_UNLOCKED;

TaskHandle_t twai_rx_task[CAN_BUS_MAX] = {NULL};
QueueHandle_t twai_rx_queue[CAN_BUS_MAX] = {NULL};

static TaskHandle_t twai_recovery_task[CAN_BUS_MAX] = {NULL};
static const char *TAG = "can_platform";

#define CAN_NOTIFY_BUS_OFF (1UL << 0)

static bool IRAM_ATTR twai_rx_cb(twai_node_handle_t handle, const twai_rx_done_event_data_t *edata, void *user_ctx)
{
    const uint32_t bus_id = (uint32_t)(uintptr_t)user_ctx;
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    uint8_t recv_buff[8] = {};
    twai_frame_t rx_frame = {
        .buffer = recv_buff,
        .buffer_len = sizeof(recv_buff),
    };

    if (twai_node_receive_from_isr(handle, &rx_frame) == ESP_OK)
    {
        if (rx_frame.header.dlc <= 8)
        {
            can_item_t item = {0};

            item.id = rx_frame.header.id;
            item.dlc = rx_frame.header.dlc;
            for (uint32_t i = 0; i < item.dlc; ++i)
            {
                item.data[i] = recv_buff[i];
            }

            if (bus_id < CAN_BUS_MAX &&  twai_rx_queue[bus_id] != NULL)
            {
                xQueueSendFromISR(twai_rx_queue[bus_id], &item, &xHigherPriorityTaskWoken);
            }
        }
    }
    return xHigherPriorityTaskWoken == pdTRUE;
}

static bool IRAM_ATTR twai_tx_done_cb(twai_node_handle_t handle, const twai_tx_done_event_data_t *edata, void *user_ctx)
{
    const uint32_t bus_id = (uint32_t)(uintptr_t)user_ctx;

    if (bus_id >= CAN_BUS_MAX || edata == NULL || edata->done_tx_frame == NULL)
    {
        return false;
    }

    portENTER_CRITICAL_ISR(&can_mux);

    for (uint32_t mbn = 0; mbn < VIRT_MBX_MAX; ++mbn)
    {
        if (edata->done_tx_frame == &virt_mbx[bus_id][mbn].twai_frame)
        {
            virt_mbx[bus_id][mbn].transmitting = 0;
            break;
        }
    }

    portEXIT_CRITICAL_ISR(&can_mux);
    return false;
}

static bool IRAM_ATTR twai_state_change_cb(twai_node_handle_t handle, const twai_state_change_event_data_t *edata, void *user_ctx)
{
    const uint32_t bus_id = (uint32_t)(uintptr_t)user_ctx;
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;

    if (edata->new_sta == TWAI_ERROR_BUS_OFF && bus_id < CAN_BUS_MAX && twai_recovery_task[bus_id] != NULL)
    {
        xTaskNotifyFromISR(twai_recovery_task[bus_id], CAN_NOTIFY_BUS_OFF, eSetBits, &xHigherPriorityTaskWoken);
    }
    return xHigherPriorityTaskWoken == pdTRUE;
}

void platform_can_rx_task(void *user_ctx)
{
    const uint32_t bus_id = (uint32_t)(uintptr_t)user_ctx;
    can_item_t item;

    while (twai_rx_queue[bus_id])
    {
        if (xQueueReceive(twai_rx_queue[bus_id], &item, portMAX_DELAY) == pdPASS)
        {
            platform_can_msg_recieve(bus_id, &item);
        }
    }
}

static void platform_can_recovery_task(void *user_ctx)
{
    const uint32_t bus_id = (uint32_t)(uintptr_t)user_ctx;
    uint32_t notification;

    for (;;)
    {
        if (xTaskNotifyWait(0, UINT32_MAX, &notification, portMAX_DELAY) == pdTRUE && (notification & CAN_NOTIFY_BUS_OFF))
        {
            const esp_err_t err = twai_node_recover(node_hdl[bus_id]);

            if (err != ESP_OK && err != ESP_ERR_INVALID_STATE)
            {
                ESP_LOGE(TAG, "TWAI recovery failed on bus %u: %s", bus_id, esp_err_to_name(err));
            }
            // Нужны эксперименты, нужно ли сбрасывать руками
            // portENTER_CRITICAL(&can_mux);
            // for (int mbn = 0; mbn < VIRT_MBX_MAX; ++mbn)
            // {
            //     virt_mbx[bus_id][mbn].transmitting = 0;
            // }
            // portEXIT_CRITICAL(&can_mux);
        }
    }
}

void platform_can_init(uint32_t bus_id, uint32_t bus_speed, uint32_t rx_pin, uint32_t tx_pin)
{
    if (bus_id >= CAN_BUS_MAX)
    {
        return;
    }

    twai_onchip_node_config_t node_config = {
        .io_cfg = {
            .tx = (gpio_num_t)tx_pin,
            .rx = (gpio_num_t)rx_pin,
            .quanta_clk_out = GPIO_NUM_NC,
            .bus_off_indicator = GPIO_NUM_NC,
        },
        .bit_timing = {
            .bitrate = bus_speed,
        },
        .tx_queue_depth = QUEUE_LENGH,
        .intr_priority = 0,
        .fail_retry_cnt = 0,
    };

    ESP_ERROR_CHECK(twai_new_node_onchip(&node_config, &node_hdl[bus_id]));

    twai_event_callbacks_t user_cbs = {
        .on_rx_done = twai_rx_cb,
        .on_tx_done = twai_tx_done_cb,
        .on_state_change = twai_state_change_cb,
        .on_error = NULL
    };
    ESP_ERROR_CHECK(twai_node_register_event_callbacks(node_hdl[bus_id], &user_cbs, (void *)(uintptr_t)bus_id));

    twai_rx_queue[bus_id] = xQueueCreate(QUEUE_LENGH, sizeof(can_item_t));
    ESP_ERROR_CHECK(twai_rx_queue[bus_id] ? ESP_OK : ESP_FAIL);

    // Создаем задачу FreeRTOS
    xTaskCreatePinnedToCore(
        platform_can_rx_task,   // Функция, которая будет выполняться
        "CAN_Task",             // Имя задачи (для отладки)
        4096,                   // Размер стека в байтах
        (void *)(uintptr_t)bus_id, // Параметры задачи
        1,                      // Приоритет задачи (1 - низкий, вполне достаточно)
        &twai_rx_task[bus_id],  // Хэндл задачи
        tskNO_AFFINITY          // На каком ядре запускать
    );

    xTaskCreatePinnedToCore(
        platform_can_recovery_task,
        "CAN_Recover",
        3072,
        (void *)(uintptr_t)bus_id,
        2,
        &twai_recovery_task[bus_id],
        tskNO_AFFINITY
    );

    ESP_ERROR_CHECK(twai_node_enable(node_hdl[bus_id]));
}

void platform_can_init_mb(uint32_t bus_id, uint32_t mbn, uint32_t id, uint32_t dlc, bool for_rx)
{
    if (bus_id >= CAN_BUS_MAX || mbn >= VIRT_MBX_MAX || dlc > 8)
    {
        ESP_LOGE(TAG, "No mailbox for id: %u", id);
        return;
    }

    virt_mbx[bus_id][mbn].twai_frame.header.id = id;
    virt_mbx[bus_id][mbn].twai_frame.header.dlc = dlc;
    virt_mbx[bus_id][mbn].twai_frame.header.ide = 0;
    virt_mbx[bus_id][mbn].twai_frame.header.rtr = 0;
    virt_mbx[bus_id][mbn].twai_frame.header.fdf = 0;
    virt_mbx[bus_id][mbn].twai_frame.header.brs = 0;
    virt_mbx[bus_id][mbn].twai_frame.header.esi = 0;

    virt_mbx[bus_id][mbn].twai_frame.buffer = virt_mbx[bus_id][mbn].buffer;
    virt_mbx[bus_id][mbn].twai_frame.buffer_len = dlc;
    virt_mbx[bus_id][mbn].transmitting = 0;
    virt_mbx[bus_id][mbn].arrived = 0;
    virt_mbx[bus_id][mbn].for_rx = for_rx;
}

void platform_can_init_rx_mb(uint32_t bus_id, uint32_t mbn, uint32_t id, uint32_t dlc)
{
    platform_can_init_mb(bus_id, mbn, id, dlc, true);
}

void platform_can_init_tx_mb(uint32_t bus_id, uint32_t mbn, uint32_t id, uint32_t dlc)
{
    platform_can_init_mb(bus_id, mbn, id, dlc, false);
}

void platform_can_msg_recieve(uint32_t bus_id, const can_item_t *can_frame)
{
    if (bus_id >= CAN_BUS_MAX || can_frame == NULL || can_frame->dlc > 8)
    {
        return;
    }

    portENTER_CRITICAL(&can_mux);

    for (int mbn = 0; mbn < VIRT_MBX_MAX; ++mbn)
    {
        if (virt_mbx[bus_id][mbn].for_rx && can_frame->id == virt_mbx[bus_id][mbn].twai_frame.header.id)
        {
            memset(virt_mbx[bus_id][mbn].buffer, 0, 8);
            memcpy(virt_mbx[bus_id][mbn].buffer, can_frame->data, can_frame->dlc);
            virt_mbx[bus_id][mbn].arrived = 1;
            break;
        }
    }

    portEXIT_CRITICAL(&can_mux);
}

// Общая отправка для всех вариантов TX.
// Один mailbox хранит один кадр до on_tx_done callback.
static bool platform_can_send_frame(uint32_t bus_id, uint32_t mbn, uint32_t id, uint8_t dlc, const uint8_t *data)
{
    if (bus_id >= CAN_BUS_MAX || mbn >= VIRT_MBX_MAX || node_hdl[bus_id] == NULL || data == NULL)
    {
        return false;
    }

    if (dlc != CAN_DLC_FROM_MAILBOX && dlc > 8)
    {
        return false;
    }

    virtual_mailbox_t *mb = &virt_mbx[bus_id][mbn];

    if (mb->for_rx)
    {
        return false;
    }

    portENTER_CRITICAL(&can_mux);

    if (mb->transmitting)
    {
        portEXIT_CRITICAL(&can_mux);
        return false;
    }

    if (id != CAN_ID_FROM_MAILBOX)
    {
        mb->twai_frame.header.id = id;
    }

    if (dlc != CAN_DLC_FROM_MAILBOX)
    {
        mb->twai_frame.header.ide = 0;
        mb->twai_frame.header.rtr = 0;
        mb->twai_frame.header.fdf = 0;
        mb->twai_frame.header.brs = 0;
        mb->twai_frame.header.esi = 0;
        mb->twai_frame.header.dlc = dlc;
    }
    else
    {
        dlc = mb->twai_frame.header.dlc;
    }

    memset(mb->buffer, 0, sizeof(mb->buffer));
    memcpy(mb->buffer, data, dlc);

    mb->twai_frame.buffer = mb->buffer;
    mb->twai_frame.buffer_len = dlc;

    // Резервируем mailbox
    mb->transmitting = 1;

    portEXIT_CRITICAL(&can_mux);

    // Запуск передачи вне критической секции
    const esp_err_t err = twai_node_transmit(
        node_hdl[bus_id],
        &mb->twai_frame,
        0
    );

    if (err != ESP_OK)
    {
        portENTER_CRITICAL(&can_mux);
        mb->transmitting = 0;
        portEXIT_CRITICAL(&can_mux);

        return false;
    }

    return true;
}

void platform_can_xmit_mb(uint32_t bus_id, uint32_t mbn, uint64_t msg)
{
    const uint8_t data[8] = {
        (uint8_t)(msg >> 0),
        (uint8_t)(msg >> 8),
        (uint8_t)(msg >> 16),
        (uint8_t)(msg >> 24),
        (uint8_t)(msg >> 32),
        (uint8_t)(msg >> 40),
        (uint8_t)(msg >> 48),
        (uint8_t)(msg >> 56)
    };

    platform_can_send_frame(bus_id, mbn, CAN_ID_FROM_MAILBOX, CAN_DLC_FROM_MAILBOX, data);
}

void platform_can_dyn_xmit_mb(uint32_t bus_id, uint32_t mbn, uint32_t id, uint32_t dlc, uint64_t msg)
{
    if (dlc > 8)
    {
        return;
    }

    const uint8_t data[8] = {
        (uint8_t)(msg >> 0),
        (uint8_t)(msg >> 8),
        (uint8_t)(msg >> 16),
        (uint8_t)(msg >> 24),
        (uint8_t)(msg >> 32),
        (uint8_t)(msg >> 40),
        (uint8_t)(msg >> 48),
        (uint8_t)(msg >> 56)
    };

    platform_can_send_frame(bus_id, mbn, id, (uint8_t)dlc, data);
}

void platform_can_xmit_array_mb(uint32_t bus_id, uint32_t mbn, const uint8_t *data)
{
    platform_can_send_frame(bus_id, mbn, CAN_ID_FROM_MAILBOX, CAN_DLC_FROM_MAILBOX, data);
}

void platform_can_dyn_xmit_array_mb(uint32_t bus_id, uint32_t mbn, uint32_t id, uint32_t dlc, const uint8_t *data)
{
    if (dlc > 8)
    {
        return;
    }

    platform_can_send_frame(bus_id, mbn, id, (uint8_t)dlc, data);
}

uint64_t platform_can_get_mb_data(uint32_t bus_id, uint32_t mbn)
{
    if (bus_id >= CAN_BUS_MAX || mbn >= VIRT_MBX_MAX)
    {
        return 0;
    }

    uint8_t *buffer = virt_mbx[bus_id][mbn].buffer;

    portENTER_CRITICAL(&can_mux);
    virt_mbx[bus_id][mbn].arrived = 0;
    uint64_t data = (uint64_t)buffer[0] << 0 |
                    (uint64_t)buffer[1] << 8 |
                    (uint64_t)buffer[2] << 16 |
                    (uint64_t)buffer[3] << 24 |
                    (uint64_t)buffer[4] << 32 |
                    (uint64_t)buffer[5] << 40 |
                    (uint64_t)buffer[6] << 48 |
                    (uint64_t)buffer[7] << 56;
    portEXIT_CRITICAL(&can_mux);

    return data;
}

uint8_t platform_can_get_mb_array(uint32_t bus_id, uint32_t mbn, uint8_t *data, uint8_t len)
{
    if (bus_id >= CAN_BUS_MAX || mbn >= VIRT_MBX_MAX || data == NULL)
    {
        return 0;
    }

    portENTER_CRITICAL(&can_mux);
    virt_mbx[bus_id][mbn].arrived = 0;
    if (len > virt_mbx[bus_id][mbn].twai_frame.header.dlc)
    {
        len = virt_mbx[bus_id][mbn].twai_frame.header.dlc;
    }
    memcpy(data, virt_mbx[bus_id][mbn].buffer, len);
    portEXIT_CRITICAL(&can_mux);
    return len;
}

uint32_t platform_can_get_mb_dlc(uint32_t bus_id, uint32_t mbn)
{
    if (bus_id >= CAN_BUS_MAX || mbn >= VIRT_MBX_MAX)
    {
        return 0;
    }
    uint32_t dlc;

    portENTER_CRITICAL(&can_mux);
    dlc = virt_mbx[bus_id][mbn].twai_frame.header.dlc;
    portEXIT_CRITICAL(&can_mux);

    return dlc;
}

uint32_t platform_can_is_message_arrived(uint32_t bus_id, uint32_t mbn)
{
    if (bus_id >= CAN_BUS_MAX || mbn >= VIRT_MBX_MAX)
    {
        return 0;
    }

    uint32_t arrived;
    portENTER_CRITICAL(&can_mux);
    arrived = virt_mbx[bus_id][mbn].arrived;
    portEXIT_CRITICAL(&can_mux);
    return arrived;
}

uint32_t platform_can_is_message_sent(uint32_t bus_id, uint32_t mbn)
{
    if (bus_id >= CAN_BUS_MAX || mbn >= VIRT_MBX_MAX)
    {
        return 0;
    }

    uint32_t transmitting;
    portENTER_CRITICAL(&can_mux);
    transmitting = virt_mbx[bus_id][mbn].transmitting;
    portEXIT_CRITICAL(&can_mux);

    return transmitting ? 0 : 1;
}