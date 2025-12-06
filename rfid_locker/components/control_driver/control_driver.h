#define LEDC_TIMER              LEDC_TIMER_0
#define LEDC_MODE               LEDC_LOW_SPEED_MODE
#define SERVO_PWM_GPIO          (19) // Define the output GPIO
#define LEDC_CHANNEL            LEDC_CHANNEL_0
#define LEDC_DUTY_RES           LEDC_TIMER_13_BIT // Set duty resolution to 13 bits
#define LEDC_DUTY               (4096) // Set duty to 50%. (2 ** 13) * 50% = 4096
#define LEDC_FREQUENCY          (50) // Frequency in Hertz

#pragma once

//Lib for servo
#include <stdio.h>
#include "driver/ledc.h"
#include "esp_err.h"
#include "freertos/FreeRTOS.h"
#include "hal/ledc_types.h"

//Lib for strip LED WS2812
#include "freertos/task.h"
#include "led_strip.h"

#define LED_STRIP_LED_NUMBERS       (8)
#define WS2812_GPIO                 (0)
#define LED_STRIP_RMT_RES_HZ  (10 * 1000 * 1000)

//Lib for buzzer
#define BUZZER_GPIO         (18)
#include "driver/gpio.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Khởi tạo Servo
 */
esp_err_t servo_init(void);

/**
 * @brief Allows setting the servo to a specific position between 0 and 180 degrees
 * The pos parameter ranges from 1 to 20, with each value corresponding to a different PWM duty 
 * cycle

 * Position 1 corresponds to 0 degrees, and position 20 corresponds to 180 degrees
 */
void servo_pos(int pos);

/**
 * @brief Khởi tạo WS2812
 */
esp_err_t led_strip_init(led_strip_handle_t* led_strip);

/**
 * @brief Khởi tạo Buzzer
 */
esp_err_t buzzer_init(void);

/**
 * @brief Bật đèn
 */
void turn_strip_led_on(led_strip_handle_t* led_strip);

/**
 * @brief Tắt đèn
 */
void turn_strip_led_off(led_strip_handle_t* led_strip);

/**
 * @brief Khi quét thẻ nếu hợp lệ thì beep 2 lần
 */
void beep_two_time(void);


#ifdef __cplusplus
}
#endif