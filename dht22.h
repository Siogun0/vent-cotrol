#pragma once

#include <Arduino.h>
#include <stdint.h>

struct DHT22Data {
  float temperature;
  float humidity;
  uint32_t last_update_ms;
};

// Запускает задачу опроса датчика. Возвращает false, если не удалось
// создать Mutex или задачу FreeRTOS.
bool tempSensorInit();

// Копирует последние успешно полученные измерения.
// Возвращает false, если измерений ещё нет или аргумент равен NULL.
bool dht22GetData(DHT22Data *data);
