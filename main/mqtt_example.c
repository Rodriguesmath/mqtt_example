#include <stdio.h>
#include <string.h>
#include "nvs_flash.h"
#include "esp_wifi.h"
#include "esp_event.h"
#include "esp_netif.h"
#include "protocol_examples_common.h" 
#include "mqtt_client.h"
#include "esp_log.h"

// A conexão WIFI foi feita via idf.py menuconfig

static const char *TAG = "MQTT_TUTORIAL";
#define BROKER_URL "mqtt://192.168.1.7" // IP do Broker (na minha máquina) que eu usei para a atividade
// Atualizei o código original para conseguir me inscrever no topico e enviar mensagens
static void mqtt_event_handler(void *handler_args, esp_event_base_t base, int32_t event_id, void *event_data) {
    esp_mqtt_event_handle_t event = event_data;
    switch ((esp_mqtt_event_id_t)event_id) {
        case MQTT_EVENT_CONNECTED:
            ESP_LOGI(TAG, "Conectado ao Broker!");
            esp_mqtt_client_publish(event->client, "ifpb/c6/status", "ESP32 Ativo", 0, 1, 0);
            esp_mqtt_client_subscribe(event->client, "ifpb/c6/comando", 0);
            break;
        // A felicidade toda foi ver a mensagem chegando
        case MQTT_EVENT_DATA:
            ESP_LOGI(TAG, "MENSAGEM RECEBIDA DO MQTTX!");
            printf("Tópico: %.*s\r\n", event->topic_len, event->topic);
            printf("Dados: %.*s\r\n", event->data_len, event->data);
            break;

        case MQTT_EVENT_DISCONNECTED:
            ESP_LOGW(TAG, "MQTT Desconectado");
            break;
        default:
            break;
    }
}

void app_main(void) {
    ESP_ERROR_CHECK(nvs_flash_init());
    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());
    ESP_ERROR_CHECK(example_connect());

    esp_mqtt_client_config_t mqtt_cfg = {
        .broker.address.uri = BROKER_URL,
    };

    esp_mqtt_client_handle_t client = esp_mqtt_client_init(&mqtt_cfg);
    esp_mqtt_client_register_event(client, ESP_EVENT_ANY_ID, mqtt_event_handler, NULL);
    esp_mqtt_client_start(client);
}


