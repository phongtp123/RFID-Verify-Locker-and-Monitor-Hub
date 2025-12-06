#include "sensor_driver.h"

static const char* TAG = "Sensor test";

void app_main(void)
{
    float humidity = 0;
    float temperature = 0;
    esp_err_t ret;

    ret = init_sensor();
    if(ret != ESP_OK){
        ESP_LOGE(TAG, "Failed to initialize all sensors");
        abort();
    }
    ESP_LOGI(TAG, "Initialize all sensors success");

    while(1){
        ret = dht_read_float_data(&humidity, &temperature);
        if(ret == ESP_OK){
            ESP_LOGI(TAG, "Humidity: %.2f%% Temperature: %.2f°C", humidity, temperature);
        }
        pir_read_data();

        vTaskDelay(pdMS_TO_TICKS(2000));
    }

}
