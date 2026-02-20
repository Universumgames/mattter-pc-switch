/*
   This example code is in the Public Domain (or CC0 licensed, at your option.)

   Unless required by applicable law or agreed to in writing, this
   software is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR
   CONDITIONS OF ANY KIND, either express or implied.
*/

#include <esp_err.h>
#include <esp_log.h>
#include <nvs_flash.h>

#include "PC_Controller.hpp"
#include "MatterManager.hpp"
#include "components/Matter_Relay.hpp"
#include "matter_components/Matter_Light.hpp"

static const char *TAG_Main = "app_main";

using namespace esp_matter;
using namespace esp_matter::attribute;
using namespace esp_matter::endpoint;
using namespace chip::app::Clusters;

constexpr auto k_timeout_seconds = 300;

#if CONFIG_ENABLE_ENCRYPTED_OTA
extern const char decryption_key_start[] asm("_binary_esp_image_encryption_key_pem_start");
extern const char decryption_key_end[] asm("_binary_esp_image_encryption_key_pem_end");

static const char *s_decryption_key = decryption_key_start;
static const uint16_t s_decryption_key_len = decryption_key_end - decryption_key_start;
#endif // CONFIG_ENABLE_ENCRYPTED_OTA

/*start of includes for onoff pin for light*/
#include <driver/gpio.h>
#define LED        ((gpio_num_t) 2)
#define DEFAULT_POWER false

PC_Controller* controller = nullptr;


extern "C" void app_main()
{
    esp_err_t err = ESP_OK;

    vTaskDelay(2000 / portTICK_PERIOD_MS);
    ESP_LOGI(TAG_Main, "Waited, now starting initialization");

    /* Initialize the ESP NVS layer */
    err |= nvs_flash_init();
    if (err != ESP_OK) {
        ESP_LOGE(TAG_Main, "Failed to initialize NVS, err: %d", err);
    }

    auto matterManager = MatterManager::getInstance();

    matterManager->init();
    //controller = new PC_Controller(LED, GPIO_NUM_NC);

    auto lightComponent = new Matter_Relay(LED, DEFAULT_POWER);
    /*lightComponent->addCallback([](uint32_t attribute_id, esp_matter_attr_val_t *val) {
        controller->turnOn();
        ESP_LOGI(TAG_Main, "Light attribute updated, attribute_id: %d \tvalue: %d", attribute_id, val->val.b);
    });*/

    matterManager->registerComponent(lightComponent);

    matterManager->initComponents();

    matterManager->startMatter();

#if CONFIG_ENABLE_ENCRYPTED_OTA
    err = esp_matter_ota_requestor_encrypted_init(s_decryption_key, s_decryption_key_len);
    if (err != ESP_OK) {
        ESP_LOGE(TAG_Main, "Failed to initialized the encrypted OTA, err: %d", err);
    }
#endif // CONFIG_ENABLE_ENCRYPTED_OTA

#if CONFIG_ENABLE_CHIP_SHELL
    esp_matter::console::diagnostics_register_commands();
    esp_matter::console::wifi_register_commands();
#if CONFIG_OPENTHREAD_CLI
    esp_matter::console::otcli_register_commands();
#endif
    esp_matter::console::init();
#endif
}
