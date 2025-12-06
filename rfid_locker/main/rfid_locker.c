#include <esp_log.h>

#include "rfid_driver.h"
#include "control_driver.h"
#include "display_driver.h"
#include "sensor_driver.h"

#include "nvs_flash.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/timers.h"
#include "freertos/event_groups.h"

#define SERVO_TASK_BIT              ( 1UL << 0UL ) /* Event bit 0 of Servo task , set when lock. */
#define LED_TASK_BIT                ( 1UL << 1UL ) /* Event bit 1 of LED task , set when lock. */
#define BUZZER_TASK_BIT             ( 1UL << 2UL ) /* Event bit 1 of Buzzer task , set when lock. */
#define AUTO_RELOAD_TIMER_PERIOD    ( pdMS_TO_TICKS( 5000 ) )

static const char *TAG = "MAIN";

typedef enum {
    SERVO_PART,
    LED_PART,
    BUZZER_PART
} ControlPart;

typedef struct {
    bool locker_status;
    ControlPart region;
} ControlCommand;

typedef struct {
    char task_name[10];
    struct {
        char uid[RC522_PICC_UID_STR_BUFFER_SIZE_MAX];
    } rfid_data;
    struct {
        float temp;
        float humid;
        bool item;
    } inside_locker_data;
} ContentBuffer;

static rc522_handle_t scanner               = NULL;
static rc522_driver_handle_t rfid_driver    = NULL;
static led_strip_handle_t led_strip         = NULL;
static bool locker_state                    = false;
static ContentBuffer* display_content;

static void rc522_handler   (void* arg, esp_event_base_t base, int32_t event_id, void* event_data);
static void sensor_handler  (TimerHandle_t xTimer);

static void rfid_verify_task(void *pvParameters);
static void servo_task      (void *pvParameters);
static void LED_task        (void *pvParameters);
static void buzzer_task     (void *pvParameters);
static void display_task    (void *pvParameters);
static void wait_to_resume_task(void *pvParameters);

static QueueHandle_t        rc522_exchange_queue;
static QueueHandle_t        ServoQueue;
static QueueHandle_t        LEDQueue;
static QueueHandle_t        BuzzerQueue;
static SemaphoreHandle_t    DisplaySema; 
static TimerHandle_t        FetchSensorDataTimer;
static EventGroupHandle_t   UltilitysCheckList;

void app_main(void)
{
    esp_err_t err;
    display_content =       calloc(1, sizeof(ContentBuffer));

    rc522_exchange_queue =  xQueueCreate(1, RC522_PICC_UID_STR_BUFFER_SIZE_MAX);
    ServoQueue =            xQueueCreate(1, sizeof(ControlCommand));
    LEDQueue =              xQueueCreate(1, sizeof(ControlCommand));
    BuzzerQueue =           xQueueCreate(1, sizeof(ControlCommand));
    DisplaySema =           xSemaphoreCreateBinary();
    FetchSensorDataTimer=   xTimerCreate("fetch_sensor_timer", 
                                        AUTO_RELOAD_TIMER_PERIOD, 
                                        pdTRUE, 
                                        0, 
                                        sensor_handler);
    UltilitysCheckList =    xEventGroupCreate();

    err = nvs_flash_init();
    if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        err = nvs_flash_init();
    }
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Failed to init nvs flash");
        abort();
    }

    err = rfid_init(&scanner, &rfid_driver, rc522_handler);
    if (err != ESP_OK) {
        abort();
    }

    err = servo_init();
    if (err != ESP_OK) {
        abort();
    }

    err = led_strip_init(&led_strip);
    if (err != ESP_OK) {
        abort();
    }

    err = buzzer_init();
    if (err != ESP_OK) {
        abort();
    }

    err = init_sensor();
    if(err != ESP_OK){
        abort();
    }

    err = lcd_init();
    if (err != ESP_OK) {
        abort();
    }
    lcd_clear();

    xTaskCreate(rfid_verify_task, "rfid_task", 4096, NULL, 7, NULL);
    xTaskCreate(servo_task, "servo_task", 2048, NULL, 8, NULL);
    xTaskCreate(LED_task, "LED_task", 2048, (void*) &led_strip, 8, NULL);
    xTaskCreate(buzzer_task, "buzzer_task", 2048, NULL, 8, NULL);
    xTaskCreate(display_task, "display_task", 4096, NULL, 4, NULL);
    xTaskCreate(wait_to_resume_task, "w2r_task", 2048, NULL, 6, NULL);
    if(FetchSensorDataTimer != NULL){
        xTimerStart(FetchSensorDataTimer, 0);
    }

}

static void rc522_handler(void *arg, esp_event_base_t base, int32_t event_id, void *data)
{
    rc522_picc_state_changed_event_t *event = (rc522_picc_state_changed_event_t *) data;
    rc522_picc_t *picc = event->picc;
    char uid_str[RC522_PICC_UID_STR_BUFFER_SIZE_MAX];

    if (picc->state == RC522_PICC_STATE_ACTIVE) {
        rc522_picc_uid_to_str(&picc->uid, uid_str, sizeof(uid_str));
        xQueueSendToBack(rc522_exchange_queue, uid_str, portMAX_DELAY);
    }
}

static void rfid_verify_task(void *pvParameters){
    char uid[RC522_PICC_UID_STR_BUFFER_SIZE_MAX];
    BaseType_t xStatus;
    ControlCommand command;

    while(1){
        xStatus = xQueueReceive(rc522_exchange_queue, uid, portMAX_DELAY);
        if(xStatus == pdPASS){
            if(strcmp(uid, "5B 89 AF 05") == 0){
                if(locker_state == false){
                    ESP_LOGI(TAG, "ID Accepted, Process lock the locker");
                    command.locker_status = locker_state;
                    command.region = LED_PART;
                    xQueueSendToBack(LEDQueue, &command, portMAX_DELAY);
                    command.region = BUZZER_PART;
                    xQueueSendToBack(BuzzerQueue, &command, portMAX_DELAY);
                    command.region = SERVO_PART;
                    xQueueSendToBack(ServoQueue, &command, portMAX_DELAY);
                    locker_state = true;
                }
                else{
                    ESP_LOGI(TAG, "ID Accepted, Process open the locker");

                    xTimerStop(FetchSensorDataTimer, 0);

                    command.locker_status = locker_state;
                    command.region = LED_PART;
                    xQueueSendToBack(LEDQueue, &command, portMAX_DELAY);
                    command.region = BUZZER_PART;
                    xQueueSendToBack(BuzzerQueue, &command, portMAX_DELAY);
                    command.region = SERVO_PART;
                    xQueueSendToBack(ServoQueue, &command, portMAX_DELAY);

                    strcpy(display_content->task_name, "rfid");
                    strcpy(display_content->rfid_data.uid, uid);
                    xSemaphoreGive(DisplaySema);

                    locker_state = false;
                }
            }
            else{
                ESP_LOGE(TAG, "ID Not Verify!");
            }

            // Hiển thị "Welcome ID : abcxyz" lên LCD 
        }
    }
}

static void servo_task (void *pvParameters){
    ControlCommand recv_command;
    BaseType_t xStatus;

    while(1){
        xStatus = xQueueReceive(ServoQueue, &recv_command, portMAX_DELAY);
        if(xStatus == pdPASS){
            if(recv_command.region == SERVO_PART){
                if(recv_command.locker_status == true){
                    // Process open locker
                    servo_pos(3);
                } else {
                    // Process lock locker
                    servo_pos(15);
                    xEventGroupSetBits( UltilitysCheckList, SERVO_TASK_BIT );
                }
            } else {
                ESP_LOGE(TAG, "Wrong command part for servo task");
            }
        }
    }
}

static void LED_task (void *pvParameters){
    ControlCommand recv_command;
    BaseType_t xStatus;
    led_strip_handle_t* led_strip = (led_strip_handle_t*) pvParameters;

    while(1){
        xStatus = xQueueReceive(LEDQueue, &recv_command, portMAX_DELAY);
        if(xStatus == pdPASS){
            if(recv_command.region == LED_PART){
                if(recv_command.locker_status == true){
                    // Process open locker
                    turn_strip_led_on(led_strip);
                } else {
                    // Process lock locker
                    turn_strip_led_off(led_strip);
                    xEventGroupSetBits( UltilitysCheckList, LED_TASK_BIT );
                }
            } else {
                ESP_LOGE(TAG, "Wrong command part for LED task");
            }
        }
    }
}

static void buzzer_task (void *pvParameters){
    ControlCommand recv_command;
    BaseType_t xStatus;

    while(1){
        xStatus = xQueueReceive(BuzzerQueue, &recv_command, portMAX_DELAY);
        if(xStatus == pdPASS){
            if(recv_command.region == BUZZER_PART){
                if(recv_command.locker_status == true){
                    // Process open locker
                    beep_two_time();
                } else {
                    // Process lock locker
                    beep_two_time();
                    xEventGroupSetBits( UltilitysCheckList, BUZZER_TASK_BIT );
                }
            } else {
                ESP_LOGE(TAG, "Wrong command part for Buzzer task");
            }
        }
    }
}

static void display_task (void *pvParameters){
    BaseType_t xStatus;
    char item_status[15];
    while(1){
        xStatus = xSemaphoreTake(DisplaySema, portMAX_DELAY);
        if(xStatus == pdPASS){
            if(strcmp(display_content->task_name, "rfid") == 0){
                lcd_clear();
                lcd_put_cursor(0, 0);                   
                lcd_send_string("Welcome!");
                lcd_put_cursor(1, 0);                   
                lcd_send_string("ID: %s", display_content->rfid_data.uid);
            } else {
                if(display_content->inside_locker_data.item == true){
                    strcpy(item_status, "Have Items");
                } else {
                    strcpy(item_status, "No Item");
                }

                lcd_clear();
                lcd_put_cursor(0, 0);                   
                lcd_send_string("Temp: %.2f*C", display_content->inside_locker_data.temp);
                lcd_put_cursor(1, 0);                   
                lcd_send_string("Humid: %.2f%%", display_content->inside_locker_data.humid);
                vTaskDelay(pdMS_TO_TICKS(3000));

                lcd_clear();
                lcd_put_cursor(0, 0);
                lcd_send_string("Status:%s", item_status);
                vTaskDelay(pdMS_TO_TICKS(3000));

            } 
        }
    }
}

static void sensor_handler (TimerHandle_t xTimer){
    float humidity = 0;
    float temperature = 0;
    bool item;
    esp_err_t ret;

    ret = dht_read_float_data(&humidity, &temperature);
    if(ret == ESP_OK){
        int pir_data = pir_read_data();
        if (pir_data == 0){
            item = true;
        } else {
            item = false;
        }

        strcpy(display_content->task_name, "sensor");
        display_content->inside_locker_data.temp = temperature;
        display_content->inside_locker_data.humid = humidity;
        display_content->inside_locker_data.item = item;
        xSemaphoreGive(DisplaySema);
    }
}

static void wait_to_resume_task(void *pvParameters)
{
    const EventBits_t xBitsToWaitFor = ( SERVO_TASK_BIT | LED_TASK_BIT | BUZZER_TASK_BIT );
    EventBits_t xEventGroupValue;

    while(1){
        xEventGroupValue = xEventGroupWaitBits(UltilitysCheckList, 
                                            xBitsToWaitFor,
                                            pdTRUE,
                                            pdTRUE,
                                            portMAX_DELAY);
                                            
        if((xEventGroupValue & xBitsToWaitFor) == xBitsToWaitFor) {
            xTimerReset(FetchSensorDataTimer, 0);
        }
    }
}