#include "Matter_Light.hpp"
#include "../../lib/MatterHelper/src/MatterManager.hpp"

#include <esp_log.h>
#include <stdlib.h>
#include <string.h>

#include <device.h>
#include <led_driver.h>
#include <freertos/task.h>

using namespace esp_matter;
using namespace esp_matter::attribute;
using namespace esp_matter::endpoint;
using namespace chip::app::Clusters;

const char *TAG_MatterLight = "Matter_Light";

static void flash_led(gpio_num_t pin)
{
    esp_rom_gpio_pad_select_gpio(pin);
    gpio_set_direction(pin, GPIO_MODE_OUTPUT);
    gpio_set_level(pin, 1);
    vTaskDelay(100 / portTICK_PERIOD_MS);
    gpio_set_level(pin, 0);
}

/* Do any conversions/remapping for the actual value here */

static esp_err_t app_driver_light_set_on_off(esp_matter_attr_val_t *val, gpio_num_t pin)
{
    ESP_LOGI(TAG_MatterLight, "Changing the GPIO LED!");

    if (val->val.b) {
        flash_led(pin);
    }

    return ESP_OK;
}


app_driver_handle_t app_driver_light_init()
{
    /* Initialize led */
    led_driver_config_t config = led_driver_get_config();
    led_driver_handle_t handle = led_driver_init(&config);
    return (app_driver_handle_t)handle;
}

void Matter_Light::initComponent() {
    app_driver_handle_t light_handle = app_driver_light_init();

    on_off_light::config_t light_config;
    light_config.on_off.on_off = initialState;
    light_config.on_off_lighting.start_up_on_off = nullptr;
    endpoint_t *endpoint = on_off_light::create(getMatterManager()->getNode(), &light_config, esp_matter::ENDPOINT_FLAG_NONE, light_handle);

    endpoint_id = endpoint::get_id(endpoint);

    ESP_LOGI(TAG_MatterLight, "Light created with endpoint_id %d", endpoint_id);
}

/** Set defaults for light driver
 *
 * Set the attribute drivers to their default values from the created data model.
 *
 * @param[in] endpoint_id Endpoint ID of the driver.
 *
 * @return ESP_OK on success.
 * @return error in case of failure.
 */
esp_err_t app_driver_light_set_defaults(uint16_t endpoint_id, attribute_t **attributePtr)
{
    esp_err_t err = ESP_OK;
    node_t *node = node::get();
    endpoint_t *endpoint = endpoint::get(node, endpoint_id);
    cluster_t *cluster = NULL;

    esp_matter_attr_val_t val = esp_matter_invalid(NULL);


    /* Setting power */
    cluster = cluster::get(endpoint, OnOff::Id);
    *attributePtr = attribute::get(cluster, OnOff::Attributes::OnOff::Id);
    attribute::get_val(*attributePtr, &val);
    // do not reset value on startup for pc switch
    //err |= app_driver_light_set_on_off(&val);

    return err;
}

void Matter_Light::postSetup() {
    app_driver_light_set_defaults(endpoint_id, &attributePtr);
}

bool Matter_Light::eventHandler(app_driver_handle_t driver_handle, uint32_t cluster_id, uint32_t attribute_id, esp_matter_attr_val_t* val) {
    if (cluster_id == OnOff::Id) {
        if (attribute_id == OnOff::Attributes::OnOff::Id) {
            callback(attribute_id, val);
            return app_driver_light_set_on_off(val, pin) == ESP_OK;
        }
    }
    return false;
}
