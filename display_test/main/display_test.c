#include "display_driver.h"

void app_main(void)
{
    lcd_init();
    lcd_clear();

    lcd_put_cursor(0, 0);                   
    lcd_send_string("Welcome");
    lcd_put_cursor(1, 0);                   
    lcd_send_string("Temperature: %d", 50);
}
