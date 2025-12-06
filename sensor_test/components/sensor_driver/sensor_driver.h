#define DHT11_SENSOR_GPIO           (2)
#define PIR_SENSOR_GPIO             (3)

#define DHT_TIMER_INTERVAL          (2)
#define DHT_DATA_BITS               (40)
#define DHT_DATA_BYTES              (DHT_DATA_BITS / 8)

#pragma once

#include <stdio.h>
#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <string.h>
#include <esp_rom_sys.h>
#include "driver/gpio.h"
#include <esp_log.h>
#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Khởi tạo DHT11 và PIR sensor
 */
esp_err_t init_sensor(void);

/**
 * @brief Đọc dữ liệu DHT11
 */
esp_err_t dht_read_float_data(float *humidity, float *temperature);

/**
 * @brief Đọc dữ liệu PIR sensor
 */
void pir_read_data(void);

#ifdef __cplusplus
}
#endif