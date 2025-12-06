idf_component_register(SRCS "control_driver.c"
                      INCLUDE_DIRS "."
                      REQUIRES driver freertos hal led_strip)