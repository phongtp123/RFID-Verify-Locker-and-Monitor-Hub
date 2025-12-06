idf_component_register(SRCS "rfid_locker.c"
                    INCLUDE_DIRS "."
                    REQUIRES nvs_flash freertos rfid_driver control_driver display_driver sensor_driver)
