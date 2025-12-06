#include <esp_log.h>
#include "control_driver.h"

static const char *TAG = "Control driver";

esp_err_t servo_init(void){

    esp_err_t ret;

    ledc_timer_config_t ledc_timer = {
        .speed_mode       = LEDC_MODE,
        .timer_num        = LEDC_TIMER,
        .duty_resolution  = LEDC_DUTY_RES,
        .freq_hz          = LEDC_FREQUENCY,  
        .clk_cfg          = LEDC_AUTO_CLK
    };

    ret = ledc_timer_config(&ledc_timer);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to save PWM timer config for servo");
        return ret;
    }
    ESP_LOGI(TAG, "Save PWM timer config for servo success");

    ledc_channel_config_t ledc_channel = {
        .speed_mode     = LEDC_MODE,
        .channel        = LEDC_CHANNEL,
        .timer_sel      = LEDC_TIMER,
        .intr_type      = LEDC_INTR_DISABLE,
        .gpio_num       = SERVO_PWM_GPIO,
        .duty           = 0,
        .hpoint         = 0
    };

    ret = ledc_channel_config(&ledc_channel);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to save PWM channel config for servo");
        return ret;
    }
    ESP_LOGI(TAG, "Save PWM timer channel for servo success");

    return ESP_OK;
}

esp_err_t led_strip_init(led_strip_handle_t* led_strip){

    esp_err_t ret;

    led_strip_config_t strip_config = {
        .strip_gpio_num = WS2812_GPIO,   // The GPIO that connected to the LED strip's data line
        .max_leds = LED_STRIP_LED_NUMBERS,        // The number of LEDs in the strip,
        .color_component_format = LED_STRIP_COLOR_COMPONENT_FMT_GRB, // Pixel format of your LED strip
        .led_model = LED_MODEL_WS2812,            // LED strip model
        .flags = {
            .invert_out = false, // don't invert the output signal
        }
    };

    led_strip_rmt_config_t rmt_config = {
        .clk_src = RMT_CLK_SRC_DEFAULT,        // different clock source can lead to different power consumption
        .resolution_hz = LED_STRIP_RMT_RES_HZ, // RMT counter clock frequency
        .flags = {
            .with_dma = false, 
        }
    };

    ret = led_strip_new_rmt_device(&strip_config, &rmt_config, led_strip);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to initialize LED Strip");
        return ret;
    }
    ESP_LOGI(TAG, "Initialize LED strip object success");

    return ESP_OK;
}

esp_err_t buzzer_init(void){
    gpio_config_t buzzer_gpio = {
        .pin_bit_mask = 1ULL << BUZZER_GPIO,
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    esp_err_t ret = gpio_config(&buzzer_gpio);
    if(ret != ESP_OK){
        ESP_LOGE(TAG, "Failed to initialize Buzzer on GPIO %d", BUZZER_GPIO);
        return ret;
    }
    ESP_LOGI(TAG, "Buzzer initialized on GPIO %d", BUZZER_GPIO);
    return ESP_OK;
}


void servo_pos(int pos)
{
	
	if(pos==1)
	{
	ledc_set_duty(LEDC_MODE, LEDC_CHANNEL, 205);
	ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);	
	}
	else if (pos==2) 
	{
	ledc_set_duty(LEDC_MODE, LEDC_CHANNEL, 242);
	ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);		
	}
	else if (pos==3) 
	{
	ledc_set_duty(LEDC_MODE, LEDC_CHANNEL, 284);
	ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);		
	}else if (pos==4) 
	{
	ledc_set_duty(LEDC_MODE, LEDC_CHANNEL, 326);
	ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);		
	}else if (pos==5) 
	{
	ledc_set_duty(LEDC_MODE, LEDC_CHANNEL, 368);
	ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);		
	}else if (pos==6) 
	{
	ledc_set_duty(LEDC_MODE, LEDC_CHANNEL, 410);
	ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);		
	}else if (pos==7) 
	{
	ledc_set_duty(LEDC_MODE, LEDC_CHANNEL, 452);
	ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);		
	}else if (pos==8) 
	{
	ledc_set_duty(LEDC_MODE, LEDC_CHANNEL, 494);
	ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);		
	}else if (pos==9) 
	{
	ledc_set_duty(LEDC_MODE, LEDC_CHANNEL, 536);
	ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);		
	}else if (pos==10) 
	{
	ledc_set_duty(LEDC_MODE, LEDC_CHANNEL, 578);
	ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);		
	} 
	else if (pos==11) 
	{
	ledc_set_duty(LEDC_MODE, LEDC_CHANNEL, 600);
	ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);		
	} else if (pos==12) 
	{
	ledc_set_duty(LEDC_MODE, LEDC_CHANNEL, 662);
	ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);		
	} else if (pos==13) 
	{
	ledc_set_duty(LEDC_MODE, LEDC_CHANNEL, 704);
	ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);		
	} else if (pos==14) 
	{
	ledc_set_duty(LEDC_MODE, LEDC_CHANNEL, 746);
	ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);		
	} else if (pos==15) 
	{
	ledc_set_duty(LEDC_MODE, LEDC_CHANNEL, 788);
	ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);		
	} else if (pos==16) 
	{
	ledc_set_duty(LEDC_MODE, LEDC_CHANNEL, 830);
	ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);		
	} else if (pos==17) 
	{
	ledc_set_duty(LEDC_MODE, LEDC_CHANNEL, 872);
	ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);		
	} else if (pos==18) 
	{
	ledc_set_duty(LEDC_MODE, LEDC_CHANNEL, 914);
	ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);		
	} else if (pos==19) 
	{
	ledc_set_duty(LEDC_MODE, LEDC_CHANNEL, 956);
	ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);	
	}else if (pos==20) 
	{
	ledc_set_duty(LEDC_MODE, LEDC_CHANNEL, 1000);
	ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);		
	} 
	else
	{
		ESP_LOGI(TAG,"Invalid position");
	}
}

void turn_strip_led_on(led_strip_handle_t* led_strip){
    for (int i = 0; i < LED_STRIP_LED_NUMBERS; i++) {
        ESP_ERROR_CHECK(led_strip_set_pixel(*led_strip, i, 255, 255, 255));
        ESP_ERROR_CHECK(led_strip_refresh(*led_strip));
    }
}

void turn_strip_led_off(led_strip_handle_t* led_strip){
    ESP_ERROR_CHECK(led_strip_clear(*led_strip));
}

void beep_two_time(void){
    gpio_set_level(BUZZER_GPIO, 1);
    vTaskDelay(pdMS_TO_TICKS(80));
    gpio_set_level(BUZZER_GPIO, 0);
    vTaskDelay(pdMS_TO_TICKS(80));
    gpio_set_level(BUZZER_GPIO, 1);
    vTaskDelay(pdMS_TO_TICKS(80));
    gpio_set_level(BUZZER_GPIO, 0);
}