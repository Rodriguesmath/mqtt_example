idf_component_register(SRCS "mqtt_example.c"
                    INCLUDE_DIRS "."
                    PRIV_REQUIRES esp_wifi esp_event nvs_flash mqtt)