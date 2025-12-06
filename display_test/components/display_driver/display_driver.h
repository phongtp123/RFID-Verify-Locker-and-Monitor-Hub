#define I2C_SDA_GPIO                (5)      
#define I2C_SCL_GPIO                (6)

#define I2C_DEV_ADDR                (0x27)
#define I2C_MASTER_NUM                (0)
#define LCD_PIXEL_CLOCK_HZ          (400000)

#define I2C_MASTER_TX_BUF_DISABLE   (0)
#define I2C_MASTER_RX_BUF_DISABLE   (0)

#define I2C_NUM                     (I2C_NUM_0)
#define I2C_MASTER_TIMEOUT_MS       (1000)

// LCD command definitions
#define LCD_CMD_CLEAR_DISPLAY 0x01
#define LCD_CMD_RETURN_HOME 0x02
#define LCD_CMD_ENTRY_MODE_SET 0x06
#define LCD_CMD_DISPLAY_ON 0x0C
#define LCD_CMD_DISPLAY_OFF 0x08
#define LCD_CMD_FUNCTION_SET 0x28
#define LCD_CMD_SET_CURSOR 0x80
#define LCD_CMD_INIT_8_BIT_MODE 0x30
#define LCD_CMD_INIT_4_BIT_MODE 0x20

// #define PIN_RS  (1 << 6)
// #define PIN_RW  (1 << 5)
// #define PIN_EN  (1 << 4)
// #define PIN_BL  (1 << 7)

#pragma once

#include "driver/i2c.h"
#include <stdint.h>
#include <stdarg.h>
#include <stdio.h>
#include "esp_err.h"
#include "freertos/FreeRTOS.h"
#include "unistd.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Khởi tạo I2C LCD
 */
esp_err_t lcd_init(void);
void lcd_send_cmd(char cmd);
void lcd_send_data(char data);

/**
 * @brief Gửi content lên LCD
 */
void lcd_send_string(const char *fmt, ...);
// void lcd_send_string(char *str);

/**
 * @brief Clear màn hình LCD
 */
void lcd_clear(void);

/**
 * @brief Khởi tạo vị trí đặt content trên màn hình LCD
 */
void lcd_put_cursor(int row, int col);


#ifdef __cplusplus
}
#endif

