#define RC522_SPI_GPIO_MISO         1
#define RC522_SPI_GPIO_MOSI         10
#define RC522_SPI_GPIO_SCK          4
#define RC522_SPI_GPIO_SDA          7
#define RC522_SCANNER_GPIO_RST      -1

#pragma once

#include "esp_err.h"
#include "rc522.h"
#include "driver/rc522_spi.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Khởi tạo RFID module
 */
esp_err_t rfid_init(rc522_handle_t* scanner, rc522_driver_handle_t* driver, void* handler);

#ifdef __cplusplus
}
#endif

