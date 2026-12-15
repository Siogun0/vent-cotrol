#include "dht22.h"
#include "dhtESP32-rmt.h"

#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/semphr.h>

#define DHT22_PIN 40
#define DHTTYPE   DHT22

static TaskHandle_t dht22TaskHandle = NULL;
static SemaphoreHandle_t dht22DataMutex = NULL;

static DHT22Data dht22Data = {};
static bool dht22DataValid = false;

static void dht22Task(void *pvParameters)
{
  (void)pvParameters;

  vTaskDelay(pdMS_TO_TICKS(2000));

  while (true) {
    float humidity = 0.0f;
    float temperature = 0.0f;

    const uint8_t error = read_dht(temperature, humidity, DHT22_PIN, DHTTYPE);

    if (error == 0) {
      if (xSemaphoreTake(dht22DataMutex, portMAX_DELAY) == pdTRUE) {
        dht22Data.temperature = temperature;
        dht22Data.humidity = humidity;
        dht22Data.last_update_ms = millis();
        dht22DataValid = true;
        xSemaphoreGive(dht22DataMutex);
      }
    } else {
      Serial.printf("Error reading DHT22: %u\n", static_cast<unsigned>(error));
    }

    vTaskDelay(pdMS_TO_TICKS(10000));
  }
}

bool tempSensorInit()
{
  if (dht22TaskHandle != NULL) {
    return true; // Драйвер уже запущен.
  }

  if (dht22DataMutex == NULL) {
    dht22DataMutex = xSemaphoreCreateMutex();
    if (dht22DataMutex == NULL) {
      return false;
    }
  }

  const BaseType_t result = xTaskCreatePinnedToCore(
    dht22Task,
    "DHT22_Task",
    4096,
    NULL,
    1,
    &dht22TaskHandle,
    0
  );

  if (result != pdPASS) {
    dht22TaskHandle = NULL;
    vSemaphoreDelete(dht22DataMutex);
    dht22DataMutex = NULL;
    return false;
  }

  return true;
}

bool dht22GetData(DHT22Data *data)
{
  if (data == NULL || dht22DataMutex == NULL) {
    return false;
  }

  if (xSemaphoreTake(dht22DataMutex, portMAX_DELAY) != pdTRUE) {
    return false;
  }

  const bool valid = dht22DataValid;
  if (valid) {
    *data = dht22Data;
  }

  xSemaphoreGive(dht22DataMutex);
  return valid;
}
