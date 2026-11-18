#ifndef SENSOR_REQUEST_H
#define SENSOR_REQUEST_H

#include <AsyncTCP.h>
#include <ESPAsyncWebClient.h>
#include <ArduinoJson.h>
#include "native_variables.h"
#include <LD2410Types.h>

AsyncHttpClient client;
TaskHandle_t sensor_request_Handle = NULL;

// Внутренняя структура для хранения данных радара
// typedef LD2410Types::DetectionData RadarData;
struct RadarData : public LD2410Types::DetectionData
{};

struct AirQualityData {
    float temperature = 0.0f;
    float humidity = 0.0f;
    uint8_t aqi = 0;
    uint16_t tvoc = 0;
    uint16_t eco2 = 0;
    bool isValid = false;
    uint32_t timestamp = 0;
};


bool deserializeRadarData(const String& jsonPayload, RadarData& data)
{
  JsonDocument doc;
  DeserializationError error = deserializeJson(doc, jsonPayload);
  if (error) {
    Serial.printf("[JSON Error] Ошибка парсинга RadarData: %s\n", error.c_str());
    data = RadarData{}; // Сбрасываем структуру в значения по умолчанию
    return false;
  }

  // Системные данные
  data.timestamp = doc["timestamp_ms"] | 0UL;
  data.engineeringMode = doc["engineering_mode"] | false;

  // Базовые результаты детекции
  data.presenceDetected = doc["presence_detected"] | false;
  data.movingPresenceDetected = doc["moving_presence_detected"] | false;
  data.stationaryPresenceDetected = doc["stationary_presence_detected"] | false;
  
  // Приведение типа из int к вашему Enum типу TargetState
  int targetStateInt = doc["target_state"] | 0;
  data.targetState = static_cast<LD2410Types::TargetState>(targetStateInt);

  data.movingTargetDistance = doc["moving_target_distance_cm"] | 0;
  data.movingTargetSignal = doc["moving_target_signal"] | 0;
  data.stationaryTargetDistance = doc["stationary_target_distance_cm"] | 0;
  data.stationaryTargetSignal = doc["stationary_target_signal"] | 0;
  data.detectedDistance = doc["detected_distance_cm"] | 0;

  // Дополнительные данные датчика
  data.lightLevel = doc["light_level"] | 0;
  data.outPinStatus = doc["out_pin_status"] | 0;

  // Данные инженерного режима (движущиеся цели)
  data.movingTargetGateSignalCount = doc["moving_gate_signal_count"] | 0;
  JsonArrayConst movingSignals = doc["moving_gate_signals"];
  if (movingSignals) {
    for (int i = 0; i < 9; i++) {
      // Заполняем массив, если элемент есть в JSON, иначе пишем 0
      data.movingTargetGateSignals[i] = movingSignals[i] | 0;
    }
  }

  // Данные инженерного режима (неподвижные цели)
  data.stationaryTargetGateSignalCount = doc["stationary_gate_signal_count"] | 0;
  JsonArrayConst stationarySignals = doc["stationary_gate_signals"];
  if (stationarySignals) {
    for (int i = 0; i < 9; i++) {
      data.stationaryTargetGateSignals[i] = stationarySignals[i] | 0;
    }
  }

  return true;
}

bool deserializeAirData(const String& jsonPayload, AirQualityData& outData) {
    JsonDocument doc;

    DeserializationError error = deserializeJson(doc, jsonPayload);
    if (error) {
        Serial.printf("[JSON Error] Ошибка парсинга AirQualityData: %s\n", error.c_str());
        outData = AirQualityData{}; // Сбрасываем в значения по умолчанию
        return false;
    }

    // Оператор "|" задает безопасное значение по умолчанию, если ключ отсутствует
    outData.isValid     = doc["is_valid"]    | false;
    outData.temperature = doc["temperature"] | 0.0f;
    outData.humidity    = doc["humidity"]    | 0.0f;
    outData.aqi         = doc["aqi"]         | 0;
    outData.eco2        = doc["eco2"]        | 0;
    outData.tvoc        = doc["tvoc"]        | 0;
    
    // Фиксируем локальное время получения пакета на принимающей ESP
    outData.timestamp   = outData.isValid ? millis() : 0;

    return true;
}

void sensor_request_Task(void* period)
{
  while(true)
  {
    ulTaskNotifyTake(pdTRUE, pdMS_TO_TICKS((uint32_t)period));
    if (WiFi.status() == WL_CONNECTED)
    {
      client.get("http://sensorbedroom.local/ld2410_get", 
        [](std::shared_ptr<AsyncHttpResponse> response) {
            // Serial.printf("Body: %s\n", response->getBody().c_str());
            RadarData parsed_data;
            if (deserializeRadarData(response->getBody(), parsed_data))
            {
              var.master_bedroom_data.alive = true;
              var.master_bedroom_data.moving_flag = parsed_data.movingPresenceDetected;
              var.master_bedroom_data.static_flag = parsed_data.stationaryPresenceDetected;
              var.master_bedroom_data.presence_flag = parsed_data.presenceDetected;
              var.master_bedroom_data.light_level = parsed_data.lightLevel;

              // Serial.printf("Presence detect: %s\n", targetStateToString(parsed_data.targetState));
            }
        },
        [](HttpClientError error, const char* message) {
            Serial.printf("Error sensorbedroom: %s (%d)\n", httpClientErrorToString(error), (int)error);
        }
      );

      client.get("http://sensorbedroom.local/air_get", 
        [](std::shared_ptr<AsyncHttpResponse> response) {
            // Serial.printf("Body: %s\n", response->getBody().c_str());
            AirQualityData parsed_data;
            if (deserializeAirData(response->getBody(), parsed_data))
            {
              var.master_bedroom_data.alive = true;
              var.master_bedroom_data.temperature = parsed_data.temperature;
              var.master_bedroom_data.humidity = parsed_data.humidity;
              var.master_bedroom_data.aqi = parsed_data.aqi;
              var.master_bedroom_data.tvoc = parsed_data.tvoc;
              var.master_bedroom_data.eco2 = parsed_data.eco2;
            }
        },
        [](HttpClientError error, const char* message) {
            Serial.printf("Error sensorbedroom: %s (%d)\n", httpClientErrorToString(error), (int)error);
        }
      );
    }
  }
}

void sensor_request_init(TickType_t period)
{
  // Создаем задачу FreeRTOS
  xTaskCreate(
    sensor_request_Task,          // Функция, которая будет выполняться
    "sensor_request__Task",       // Имя задачи (для отладки)
    4096,                         // Размер стека в байтах
    (void*)period,                // Параметры задачи
    1,                            // Приоритет задачи (1 - низкий, вполне достаточно)
    &sensor_request_Handle        // Хэндл задачи
  );
}

void sensor_request_pull()
{
  xTaskNotifyGive(sensor_request_Handle);
}


#endif //SENSOR_REQUEST_H