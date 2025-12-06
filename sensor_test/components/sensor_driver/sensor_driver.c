#include "sensor_driver.h"

static const char* TAG = "Sensor Driver";

esp_err_t init_sensor(void){

    esp_err_t ret;

    gpio_config_t pir_gpio = {
        .pin_bit_mask = 1ULL << PIR_SENSOR_GPIO,
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };

    ret = gpio_config(&pir_gpio);
    if(ret != ESP_OK){
        ESP_LOGE(TAG, "Failed to initialize PIR sensor on GPIO %d", PIR_SENSOR_GPIO);
        return ret;
    }
    ESP_LOGI(TAG, "PIR sensor initialized on GPIO %d", PIR_SENSOR_GPIO);

    return ESP_OK;
}

static esp_err_t dht_await_pin_state(uint32_t timeout, int expected_pin_state, uint32_t *duration)
{
    gpio_set_direction(DHT11_SENSOR_GPIO, GPIO_MODE_INPUT);

    for (uint32_t i = 0; i < timeout; i += DHT_TIMER_INTERVAL)
    {
        esp_rom_delay_us(DHT_TIMER_INTERVAL);
        if (gpio_get_level(DHT11_SENSOR_GPIO) == expected_pin_state)
        {
            if (duration) *duration = i;
            return ESP_OK;
        }
    }
    return ESP_ERR_TIMEOUT;
}

static esp_err_t dht_fetch_data(uint8_t data[DHT_DATA_BYTES])
{
    uint32_t low_duration, high_duration;
    esp_err_t err;

    gpio_set_direction(DHT11_SENSOR_GPIO, GPIO_MODE_OUTPUT_OD);
    gpio_set_level(DHT11_SENSOR_GPIO, 0);
    esp_rom_delay_us(20000);
    gpio_set_level(DHT11_SENSOR_GPIO, 1);

    err = dht_await_pin_state(40, 0, NULL);
    if(err != ESP_OK){
        ESP_LOGE(TAG, "Phase 'B' timeout");
    }
    err = dht_await_pin_state(88, 1, NULL);
    if(err != ESP_OK){
        ESP_LOGE(TAG, "Phase 'C' timeout");
    }
    err = dht_await_pin_state(88, 0, NULL);
    if(err != ESP_OK){
        ESP_LOGE(TAG, "Phase 'D' timeout");
    }

    for (int i = 0; i < DHT_DATA_BITS; i++)
    {
            err = dht_await_pin_state(65, 1, &low_duration);
            if(err != ESP_OK){
                ESP_LOGE(TAG, "Low duration timeout");
            }
            err = dht_await_pin_state(75, 0, &high_duration);
            if(err != ESP_OK){
                ESP_LOGE(TAG, "High duration timeout");
            }

            uint8_t byte_index = i / 8;
            uint8_t bit_index = i % 8;
            if (!bit_index) data[byte_index] = 0;

            data[byte_index] |= (high_duration > low_duration) << (7 - bit_index);
    }
    
    return ESP_OK;
}

static inline int16_t dht_convert_data(uint8_t msb)
{
    int16_t result;
    result = msb * 10;
    return result;
}

static esp_err_t dht_read_data(int16_t *humidity, int16_t *temperature)
{
    uint8_t data[DHT_DATA_BYTES] = { 0 };
    esp_err_t ret;

    gpio_set_direction(DHT11_SENSOR_GPIO, GPIO_MODE_OUTPUT_OD);
    gpio_set_level(DHT11_SENSOR_GPIO, 1);

    ret = dht_fetch_data(data);

    gpio_set_direction(DHT11_SENSOR_GPIO, GPIO_MODE_OUTPUT_OD);
    gpio_set_level(DHT11_SENSOR_GPIO, 1);

    if (ret != ESP_OK){
        ESP_LOGE(TAG, "Fetch data from DHT11 failed");
        return ret;
    }

    if (data[4] != ((data[0] + data[1] + data[2] + data[3]) & 0xFF))
    {
            ESP_LOGE(TAG, "Checksum failed");
            return ESP_ERR_INVALID_CRC;
    }

    if (humidity) *humidity = dht_convert_data(data[0]);
    if (temperature) *temperature = dht_convert_data(data[2]);

    return ESP_OK;
}

esp_err_t dht_read_float_data(float *humidity, float *temperature)
{
    int16_t int_humidity, int_temperature;
    esp_err_t ret;

    ret = dht_read_data(&int_humidity, &int_temperature);
    if (ret != ESP_OK){
        ESP_LOGE(TAG, "Read data from DHT11 failed");
        return ret;
    }

    if (humidity) *humidity = int_humidity / 10.0f;
    if (temperature) *temperature = int_temperature / 10.0f;

    return ESP_OK;
}

void pir_read_data(void)
{
    int8_t data;
    data = gpio_get_level(PIR_SENSOR_GPIO);

    if(data == 1){
        ESP_LOGI(TAG, "Have Items");
    } else {
        ESP_LOGI(TAG, "No Item");
    }
}