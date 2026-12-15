#include <lvgl.h>
#include <WiFi.h>

#include <AsyncUDP.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <ESPAsyncWebClient.h>
#include <esp_wifi.h>
#include <Preferences.h>
#include <time.h>
#include <FS.h>
#include <LittleFS.h>
#include <AsyncJson.h>
#include <ArduinoJson.h>
#include <ArduinoOTA.h>
extern "C" {
#include "can_platform.h"
#include "can_node_panel_bus0.h"
}
#include "native_variables.h"

#include "screen.h"
#include "src/ui/ui.h" // Подключение сгенерированного UI
#include "src/ui/actions.h"
#include "src/ui/screens.h"
#include "src/ui/vars.h"

#include "esp_timer.h"
#include "xcp_bridge.h"
#include "scenarios.h"
#include "server.h"
#include "sensor_request.h"
#include "esp_heap_caps.h"

//===== TODO list =====================
// [ ] XCP нестабильно работает
// [x] Графика основного экрана
// [w] Опрос датчиков комнат
// [x] Вывод данный о /heap
// [ ] Плавное затухание подсветки
// [x] Переменные в общую структуру + native_variables.c
// {x} Порча heap в touchScreen / new i2c driver / new Esp Panel
// { } Дергание экрана / проблемы с доступом к PSRAM
//=====================================

#define FORMAT_LITTLEFS_IF_FAILED false //true только при первом запуске

//#define DS18B20_USED
 #define DHT22_USED

#ifdef DS18B20_USED
#include "ds18b20.h"
#elif defined(DHT22_USED)
#include "dht22.h"
#endif

volatile t_can_node_panel_bus0_input can_in;
volatile t_can_node_panel_bus0_output can_out;
uint32_t lastCanUpdateUs = 0;

const char* ntpServer = "pool.ntp.org";
const char* timeZone = "MSK-3";

Var var =
{
  .temperatureSelf = -127.0f,
  .humiditySelf = -1.0f,

  .ip_address = "---.---.---.---",
  .temperature_str = "",
  .power_str = "",
  .time_str = "",
  .can_status = status_color_GREY,
  .wifi_status = status_color_GREY,
  .bt_status = status_color_GREY,

  .wifi_ssid = "",
  .wifi_password = "",

  .brightness = 255,
  .brightness_idle = 128,
  .idle_timeout = 5,
  .idle_is_active = false,

  .scenario_id_active = 0
};



int status_bar_update_req = 0;

XcpBridge* xcpBridge_vent;
XcpBridge* xcpBridge_vent1;
Preferences prefs;


void setup() {
// Аппаратный детектор порчи кучи (Heap Corruption Detection)
// При любой порче контроллер упадет сразу же в месте порчи, а не потом
// heap_caps_register_failed_alloc_callback([](size_t size, uint32_t caps, const char* function_name) {
//     Serial.printf("MALLOC FAILED: %d bytes in %s\n", size, function_name);
// });

// Метод проверки кучи в этот момент
// heap_caps_check_integrity_all(true);

  Serial.begin(115200);
  Serial.println("\n=== ЗАПУСК ПЛАТЫ С ARDUINO_RGB_DISPLAY ===");
  // delay(5000);

  if (!native_variables_init()) {
    Serial.println("Ошибка создания native_variables mutex!");
  }
  // Инициализация CAN
  platform_can_init(CAN0, 500'000, 2, 1);
  can_node_panel_bus0_init(0, 0, 0, &can_out, &can_in);
  lastCanUpdateUs = micros();

  loadLastState();
  
  // Инициализация экрана
  screen_init();
  // Инициализация LVGL
  lv_init();
  lv_tick_set_cb(millis);
  // Регистрация экрана
  lv_display_t * display = lv_display_create(lcd->getFrameWidth(), lcd->getFrameHeight());
  lv_display_set_buffers(display, disp_draw_buf, NULL, DISP_DRAW_BUF_SIZE, LV_DISPLAY_RENDER_MODE_PARTIAL);
  lv_display_set_flush_cb(display, my_disp_flush);
  // Регистрация тачскрина в LVGL
  lv_indev_t * indev = lv_indev_create();
  lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER);
  lv_indev_set_read_cb(indev, my_touch_read);

  // Запуск графического интерфейса EEZ
  ui_init();
  // Принудительно забираем StatusBar у экрана и отдаем его верхнему слою LVGL
  lv_obj_set_parent(objects.status_bar, lv_layer_top()); 
  lv_obj_set_parent(objects.background_image, lv_layer_bottom()); 
  screen_timer_init();

  // Wi-Fi
  WiFi.mode(WIFI_STA); 
  wifi_config_t conf;
  esp_err_t res = esp_wifi_get_config(WIFI_IF_STA, &conf);
  if (res == ESP_OK)
  {
    snprintf(var.wifi_ssid, sizeof(var.wifi_ssid), "%.*s", (int)sizeof(conf.sta.ssid), (const char*)conf.sta.ssid);
    snprintf(var.wifi_password, sizeof(var.wifi_password), "%.*s", (int)sizeof(conf.sta.password), (const char*)conf.sta.password);
  }

  WiFi.begin();

  configTzTime(timeZone, ntpServer);

  tempSensorInit(&var.temperatureSelf, &var.humiditySelf);

  // TCP for XCP
  xcpBridge_vent = new XcpBridge(XCP_UDP_TCP, 18001, 20001, 0x7AE, 0x7AF, 0, MBN_NEXT_FREE_BUS_0);

  // Инициализация файловой системы
  if(!LittleFS.begin(FORMAT_LITTLEFS_IF_FAILED)){
    Serial.println("Ошибка монтирования LittleFS!");
  }
  else
  {
    unsigned int totalBytes = LittleFS.totalBytes();
    unsigned int usedBytes = LittleFS.usedBytes();
    Serial.printf("Всего места: %d байт (~%.2f МБ)\n", totalBytes, (float)totalBytes / 1024 / 1024);
    if (totalBytes > 0) Serial.printf("Использовано: %d байт, (%.2f %%)\n", usedBytes, (float)(usedBytes * 100.0f) / (float)totalBytes);

    serverRun(LittleFS);
  }
  // sensor_request_init(5000);

  // Настройка параметров OTA
  // ArduinoOTA.setPort(3232); // Порт по умолчанию 3232
  ArduinoOTA.setHostname("ventpanel"); // Имя устройства в сети
  ArduinoOTA.setPassword("1234"); // Пароль для защиты загрузки (опционально)

  // События процесса обновления
  ArduinoOTA.onStart([]() {
    String type = (ArduinoOTA.getCommand() == U_FLASH) ? "sketch" : "filesystem";
    Serial.println("Начало обновления: " + type);
  });
  
  ArduinoOTA.onEnd([]() {
    Serial.println("\nОбновление завершено!");
  });
  
  ArduinoOTA.onProgress([](unsigned int progress, unsigned int total) {
    Serial.printf("Прогресс: %u%%\r", (progress / (total / 100)));
  });
  
  ArduinoOTA.onError([](ota_error_t error) {
    Serial.printf("Ошибка[%u]: ", error);
    if (error == OTA_AUTH_ERROR) Serial.println("Ошибка авторизации");
    else if (error == OTA_BEGIN_ERROR) Serial.println("Ошибка запуска");
    else if (error == OTA_CONNECT_ERROR) Serial.println("Ошибка подключения");
    else if (error == OTA_RECEIVE_ERROR) Serial.println("Ошибка приема");
    else if (error == OTA_END_ERROR) Serial.println("Ошибка завершения");
  });

  // Запуск службы OTA
  ArduinoOTA.begin();
  Serial.println("OTA-сервер запущен");

  Serial.println("🎉 Система успешно запущена!");
}

// === Основное Loop цикл ===

void loop() {
  status_update_poll();

  lv_timer_handler_run_in_period(10);
  ui_tick();

  // Обновление CAN-таймеров
  uint32_t nowUs = micros();
  uint32_t deltaUs = nowUs - lastCanUpdateUs;
  lastCanUpdateUs = nowUs;

  can_node_panel_bus0_update_timers(deltaUs);
  if (native_variables_take_valve_update_request())
  {
    can_out.tx_now.ctrl_valve = 1;
  }
  can_node_panel_bus0_rx(&can_in);
  can_node_panel_bus0_tx(&can_out);

  saveCurrentStatePoll();

// TCP for XCP костыль
  if (xcpBridge_vent)
  {
    if(platform_can_is_message_arrived(CAN0, xcpBridge_vent->tx_mbn()))
    {
      uint8_t data[8];
      uint8_t len = platform_can_get_mb_array(CAN0, xcpBridge_vent->tx_mbn(), data, sizeof(data));
      xcpBridge_vent->receiveCanPacket(0x7AF, data, len);
    }
  }

  ArduinoOTA.handle();

}

// === ОБРАБОТЧИКИ ДЕЙСТВИЙ ===
void action_connect_wifi(lv_event_t *e) {
    if (strlen(var.wifi_ssid) == 0) {
        return;
    }

    WiFi.disconnect(false);    // Разрываем связь, не выключая радиомодуль
    WiFi.mode(WIFI_STA);       // Гарантируем активный режим клиента
    WiFi.begin(var.wifi_ssid, var.wifi_password);
}

void action_reset_request(lv_event_t *e) {
    esp_restart();
}

// === Обновление глобальных переменных статуса ===
void status_update_poll(void)
{
  if(status_bar_update_req)
  {
    status_bar_update_req = 0;
    // Время
    time_t now;
    struct tm timeinfo;
    time(&now);
    localtime_r(&now, &timeinfo);
    if(timeinfo.tm_year > (2020 - 1900))
    {
      strftime(var.time_str, sizeof(var.time_str), "%H:%M", &timeinfo);
    }
    else
    {
      strcpy(var.time_str, "--:--");
    }

    // WIFI
    switch(WiFi.status())
    {
      case WL_CONNECTED: set_var_wifi_status(status_color_GREEN); break;
      case WL_DISCONNECTED : set_var_wifi_status(status_color_GREY); break;
      case WL_IDLE_STATUS : set_var_wifi_status(status_color_YELLOW); break;
      case WL_CONNECTION_LOST  : set_var_wifi_status(status_color_RED); break;
      default : set_var_wifi_status(status_color_WHITE); break;
    }

    // Bluetooth

    // IP address
    const IPAddress ip = WiFi.localIP();
    static char ipAddress[16]; // IPv4: 15 символов + '\0'

    snprintf(ipAddress, sizeof(ipAddress), "%u.%u.%u.%u",
            static_cast<unsigned>(ip[0]),
            static_cast<unsigned>(ip[1]),
            static_cast<unsigned>(ip[2]),
            static_cast<unsigned>(ip[3]));

    set_var_ip_address(ipAddress);

    // CAN
    if(can_in.alive.valve_status && can_in.alive.power_status && can_in.alive.fan_status) set_var_can_status(status_color_GREEN);
    else if (!can_in.alive.valve_status && !can_in.alive.power_status && !can_in.alive.fan_status) set_var_can_status(status_color_RED);
    else set_var_can_status(status_color_YELLOW);

    if(can_in.alive.power_status)
    {
      snprintf(var.power_str, sizeof(var.power_str), "%.1fV %.2fA %.1fW", can_in.POWER_STATUS.V_12V, can_in.POWER_STATUS.I_12V, can_in.POWER_STATUS.P_12V);
    }
    else
    {
      snprintf(var.power_str, sizeof(var.power_str), "No power data");
    }

    // Temperature
#ifdef DS18B20_USED
  if (var.temperatureSelf > -126.0f)
    snprintf(var.temperature_str, sizeof(var.temperature_str), "%.2f°C", var.temperatureSelf);
  else
    snprintf(var.temperature_str, sizeof(var.temperature_str), "--°C");
#elif defined(DHT22_USED)
  if (var.temperatureSelf > -126.0f)
    snprintf(var.temperature_str, sizeof(var.temperature_str), "%.1f°C %.0f%%", var.temperatureSelf, var.humiditySelf);
  else
    snprintf(var.temperature_str, sizeof(var.temperature_str), "--°C --%%");
#else
  sprintf(var.temperature_str, "");
#endif

  // Rooms data
  prepare_room_data(&var.familyroom, &var.familyroom_data);
  prepare_room_data(&var.master_bedroom, &var.master_bedroom_data);
  prepare_room_data(&var.childroom, &var.childroom_data);
  }
}

// Native global variables
bool get_var_idle_is_active() {
  if (lv_display_get_inactive_time(NULL) > var.idle_timeout * 1000)
  {
    if (!var.idle_is_active)
    {
      set_brightness(var.brightness_idle);
    }
    var.idle_is_active = true;
  }
  else
  {
    if (var.idle_is_active)
    {
      set_brightness(var.brightness);
    }
    var.idle_is_active = false;
  }
  return var.idle_is_active;
}

void set_var_idle_is_active(bool value) {
    // var.idle_is_active = value;
    Serial.println("Idle is active");
}

// === СОХРАНЕНИЕ И ЗАГРУЗКА СОСТОЯНИЯ ===
uint32_t lastChangingValue = 0;

void loadLastState(void)
{
  prefs.begin("actual_state", true);
  ControlTargets loadedTargets = {};
  loadedTargets.family_room_valve       = prefs.getUChar("valve_1", 50);
  loadedTargets.master_bedroom_valve    = prefs.getUChar("valve_2", 50);
  loadedTargets.children_room_valve     = prefs.getUChar("valve_3", 50);
  loadedTargets.pantry_room_valve       = prefs.getUChar("valve_4", 50);
  loadedTargets.toilet_exhaust_valve    = prefs.getUChar("valve_5", 100);
  loadedTargets.bathroom_exhaust_valve  = prefs.getUChar("valve_6", 100);
  loadedTargets.supply_fan_speed        = prefs.getUChar("fan_1", 50);
  loadedTargets.exhaust_fan_speed       = prefs.getUChar("fan_2", 50);

  var.scenario_id_active                = prefs.getInt("scenario_id", 1);

  scenarios[MANUAL_CONTROL].family_room_valve       = prefs.getUChar("valve_1_mn", scenarios[MANUAL_CONTROL].family_room_valve);
  scenarios[MANUAL_CONTROL].master_bedroom_valve    = prefs.getUChar("valve_2_mn", scenarios[MANUAL_CONTROL].master_bedroom_valve);
  scenarios[MANUAL_CONTROL].children_room_valve     = prefs.getUChar("valve_3_mn", scenarios[MANUAL_CONTROL].children_room_valve);
  scenarios[MANUAL_CONTROL].pantry_room_valve       = prefs.getUChar("valve_4_mn", scenarios[MANUAL_CONTROL].pantry_room_valve);
  scenarios[MANUAL_CONTROL].toilet_exhaust_valve    = prefs.getUChar("valve_5_mn", scenarios[MANUAL_CONTROL].toilet_exhaust_valve);
  scenarios[MANUAL_CONTROL].bathroom_exhaust_valve  = prefs.getUChar("valve_6_mn", scenarios[MANUAL_CONTROL].bathroom_exhaust_valve);
  scenarios[MANUAL_CONTROL].supply_fan_speed        = prefs.getUChar("fan_1_mn", scenarios[MANUAL_CONTROL].supply_fan_speed);
  scenarios[MANUAL_CONTROL].exhaust_fan_speed       = prefs.getUChar("fan_2_mn", scenarios[MANUAL_CONTROL].exhaust_fan_speed);
  prefs.end();

  native_variables_set_control_targets(&loadedTargets);

  prefs.begin("settings", true);
  var.brightness = prefs.getUChar("brightness", 255);
  var.brightness_idle = prefs.getUChar("brightness_idle", 100);
  var.idle_timeout = prefs.getInt("idle_timeout", 30);
  prefs.end();

  lastChangingValue = millis();
}

void saveCurrentStatePoll(void)
{
  if(millis() - lastChangingValue > 10000)
  {
    NativePersistentState state;
    if (native_variables_get_persistent_state(&state) && prefs.begin("actual_state"))
    {
      prefs.putUChar("valve_1", state.control_targets.family_room_valve);
      prefs.putUChar("valve_2", state.control_targets.master_bedroom_valve);
      prefs.putUChar("valve_3", state.control_targets.children_room_valve);
      prefs.putUChar("valve_4", state.control_targets.pantry_room_valve);
      prefs.putUChar("valve_5", state.control_targets.toilet_exhaust_valve);
      prefs.putUChar("valve_6", state.control_targets.bathroom_exhaust_valve);
      prefs.putUChar("fan_1", state.control_targets.supply_fan_speed);
      prefs.putUChar("fan_2", state.control_targets.exhaust_fan_speed);

      prefs.putInt("scenario_id", state.scenario_id_active);

      prefs.putUChar("valve_1_mn", state.manual_control_targets.family_room_valve);
      prefs.putUChar("valve_2_mn", state.manual_control_targets.master_bedroom_valve);
      prefs.putUChar("valve_3_mn", state.manual_control_targets.children_room_valve);
      prefs.putUChar("valve_4_mn", state.manual_control_targets.pantry_room_valve);
      prefs.putUChar("valve_5_mn", state.manual_control_targets.toilet_exhaust_valve);
      prefs.putUChar("valve_6_mn", state.manual_control_targets.bathroom_exhaust_valve);
      prefs.putUChar("fan_1_mn", state.manual_control_targets.supply_fan_speed);
      prefs.putUChar("fan_2_mn", state.manual_control_targets.exhaust_fan_speed);
      prefs.end();
    }


    prefs.begin("settings");
    prefs.putUChar("brightness", var.brightness);
    prefs.putUChar("brightness_idle", var.brightness_idle);
    prefs.putInt("idle_timeout", var.idle_timeout);
    prefs.end();

    lastChangingValue = millis();
  }
}

// === Функции таймеров ===

void screen_timer_init(void)
{
  const esp_timer_create_args_t screen_timer_args = {
    .callback = &screen_timer_update,  // Указываем нашу функцию
    .name = "100 ms Screen timer"      // Имя таймера для отладки
  };
  esp_timer_handle_t screen_timer;
  esp_timer_create(&screen_timer_args, &screen_timer);
  esp_timer_start_periodic(screen_timer, 100000);
}

void screen_timer_update(void *arg)
{
  status_bar_update_req = 1;
}

//TODO delete



