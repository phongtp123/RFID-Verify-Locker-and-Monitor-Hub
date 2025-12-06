#include "display_driver.h"
#include <esp_log.h>

static const char *TAG = "Display driver";


static esp_err_t i2c_master_init()
{
    esp_err_t ret;
    int i2c_master_port = I2C_MASTER_NUM;

    i2c_config_t config = {
        .mode = I2C_MODE_MASTER, // Set as I2C master mode
        .sda_io_num = I2C_SDA_GPIO, // GPIO number for I2C SDA
        .scl_io_num = I2C_SCL_GPIO, // GPIO number for I2C SCL
        .sda_pullup_en = GPIO_PULLUP_ENABLE, // Enable pull-up on SDA line
        .scl_pullup_en = GPIO_PULLUP_ENABLE, // Enable pull-up on SCL line
        .master.clk_speed = LCD_PIXEL_CLOCK_HZ, // Set I2C clock frequency
    };

    // Configure I2C parameters with the given configuration
    ret = i2c_param_config(i2c_master_port, &config);
    if(ret != ESP_OK){
        ESP_LOGE(TAG, "Failed to save config for I2C master bus");
        return ret;
    }
    ESP_LOGI(TAG, "Save config for I2C master bus success");

    ret = i2c_driver_install(i2c_master_port, config.mode, I2C_MASTER_RX_BUF_DISABLE, I2C_MASTER_TX_BUF_DISABLE, 0);
    if(ret != ESP_OK){
        ESP_LOGE(TAG, "Failed to install I2C driver on I2C configured master bus");
        return ret;
    }
    ESP_LOGI(TAG, "I2C driver on I2C configured master bus installed");

    ESP_LOGI(TAG, "Scanning I2C bus...");

    for (int addr = 1; addr < 127; addr++) {
        i2c_cmd_handle_t cmd = i2c_cmd_link_create();
        i2c_master_start(cmd);
        i2c_master_write_byte(cmd, (addr << 1) | I2C_MASTER_WRITE, true);
        i2c_master_stop(cmd);

        esp_err_t ret = i2c_master_cmd_begin(I2C_NUM, cmd, 10 / portTICK_PERIOD_MS);
        i2c_cmd_link_delete(cmd);

        if (ret == ESP_OK) {
            ESP_LOGI(TAG, "Found device at 0x%02X", addr);
        }
    }

    return ESP_OK;
}

esp_err_t lcd_init(void)
{
    esp_err_t ret;
    ret = i2c_master_init(); // Initialize I2C master interface
    if(ret != ESP_OK){
        ESP_LOGE(TAG, "Failed to initialize I2C master interface");
        return ret;
    }

    ESP_LOGI(TAG, "LCD Initializing....");
    // 4-bit initialization sequence
    usleep(50000); // Wait for >40ms
    lcd_send_cmd(LCD_CMD_INIT_8_BIT_MODE);
    usleep(5000);  // Wait for >4.1ms
    lcd_send_cmd(LCD_CMD_INIT_8_BIT_MODE);
    usleep(200);  // Wait for >100us
    lcd_send_cmd(LCD_CMD_INIT_8_BIT_MODE);
    usleep(10000);
    lcd_send_cmd(LCD_CMD_INIT_4_BIT_MODE);  // Set 4-bit mode
    usleep(10000);

    // Display initialization
    lcd_send_cmd(LCD_CMD_FUNCTION_SET); // Function set: 4-bit mode, 2-line display, 5x8 characters
    usleep(1000);
    lcd_send_cmd(LCD_CMD_DISPLAY_OFF); // Display off
    usleep(1000);
    lcd_send_cmd(LCD_CMD_CLEAR_DISPLAY);  // Clear display
    usleep(1000);
    lcd_send_cmd(LCD_CMD_ENTRY_MODE_SET); // Entry mode set: increment cursor, no shift
    usleep(1000);
    lcd_send_cmd(LCD_CMD_DISPLAY_ON); // Display on, cursor off, blink off
    usleep(1000);

    ESP_LOGI(TAG, "LCD initialize success");
    return ESP_OK;
}

void lcd_send_string(const char *fmt, ...)
{
    char buffer[128];   // đủ cho 1 dòng LCD (hoặc tăng nếu cần)

    va_list args;
    va_start(args, fmt);
    vsnprintf(buffer, sizeof(buffer), fmt, args);
    va_end(args);

    char *str = buffer;
    while (*str) {
        lcd_send_data(*str++);
    }
}

// void lcd_send_string(char *str)
// {
//     while (*str) lcd_send_data(*str++); // Send each character of the string
// }

void lcd_send_cmd(char cmd)
{
    char data_u, data_l;
    uint8_t data_t[4];
    esp_err_t ret;
    
    data_u = (cmd & 0xf0); // Upper nibble of the command
    data_l = ((cmd << 4) & 0xf0); // Lower nibble of the command
    
    data_t[0] = data_u | 0x0C; // Enable (EN) = 1, Register Select (RS) = 0
    data_t[1] = data_u | 0x08; // Enable (EN) = 0, Register Select (RS) = 0
    data_t[2] = data_l | 0x0C; // Enable (EN) = 1, Register Select (RS) = 0
    data_t[3] = data_l | 0x08; // Enable (EN) = 0, Register Select (RS) = 0
    
    // Write data to the I2C device
    ret = i2c_master_write_to_device(I2C_NUM, I2C_DEV_ADDR, data_t, 4, 1000);
    if(ret != ESP_OK){
        ESP_LOGW(TAG, "Error in sending command");
    }
}

void lcd_send_data(char data)
{
    char data_u, data_l;
    uint8_t data_t[4];
    esp_err_t ret;
    
    data_u = (data & 0xf0); // Upper nibble of the data
    data_l = ((data << 4) & 0xf0); // Lower nibble of the data
    
    data_t[0] = data_u | 0x0D; // Enable (EN) = 1, Register Select (RS) = 1
    data_t[1] = data_u | 0x09; // Enable (EN) = 0, Register Select (RS) = 1
    data_t[2] = data_l | 0x0D; // Enable (EN) = 1, Register Select (RS) = 1
    data_t[3] = data_l | 0x09; // Enable (EN) = 0, Register Select (RS) = 1
    
    // Write data to the I2C device
    ret = i2c_master_write_to_device(I2C_NUM, I2C_DEV_ADDR, data_t, 4, 1000);
    if(ret != ESP_OK){
        ESP_LOGW(TAG, "Error in sending data");
    }
}

void lcd_clear(void)
{
    lcd_send_cmd(LCD_CMD_CLEAR_DISPLAY); // Clear display command
    usleep(5000); // Wait for the command to execute
}

void lcd_put_cursor(int row, int col) //(hàng, cột)
{
    switch (row)
    {
        case 0:
            col |= LCD_CMD_SET_CURSOR; // Set position for row 0
            break;
        case 1:
            col |= (LCD_CMD_SET_CURSOR | 0x40); // Set position for row 1
            break;
    }

    lcd_send_cmd(col); // Send command to set cursor position
}