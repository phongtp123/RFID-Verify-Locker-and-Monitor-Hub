#include <esp_log.h>
#include "rfid_driver.h"

static const char *TAG = "RFID";

esp_err_t rfid_init(rc522_handle_t* scanner, rc522_driver_handle_t* driver, void* handler){

    esp_err_t ret;

    rc522_spi_config_t config = {
        .host_id = SPI2_HOST,
        .bus_config = &(spi_bus_config_t){
            .miso_io_num = RC522_SPI_GPIO_MISO,
            .mosi_io_num = RC522_SPI_GPIO_MOSI,
            .sclk_io_num = RC522_SPI_GPIO_SCK,
        },
        .dev_config = {
            .spics_io_num = RC522_SPI_GPIO_SDA,
        },
        .rst_io_num = RC522_SCANNER_GPIO_RST,
    };

    ret = rc522_spi_create(&config, driver);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to create RFID SPI interface");
        return ret;
    }
    ESP_LOGI(TAG, "Create RFID SPI interface success");

    ret = rc522_driver_install(*driver);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to install rc522 driver scanner");
        return ret;
    }
    ESP_LOGI(TAG, "Install rc522 driver scanner success");

    rc522_config_t scanner_config = {
        .driver = *driver,
    };

    ret = rc522_create(&scanner_config, scanner);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to create scanner");
        return ret;
    }
    ESP_LOGI(TAG, "Create rc522 scanner success");

    ret = rc522_register_events(*scanner, RC522_EVENT_ANY, handler, NULL);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to add RFID events");
        return ret;
    }
    ESP_LOGI(TAG, "Add RFID events success");

    ret = rc522_start(*scanner);     // Start rfid_task
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to initialize RFID scanner");
        return ret;
    }
    ESP_LOGI(TAG, "Initialize RFID scanner success");

    return ESP_OK;
}

