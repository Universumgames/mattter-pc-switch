#include "Matter_Relay.hpp"

#include <thread>

#include "../MatterManager.hpp"

using namespace chip::app::Clusters;
using namespace esp_matter;

const char* TAG_Matter_Relay = "Matter_Relay";

void Matter_Relay::initComponent() {
    ESP_LOGI(TAG_Matter_Relay, "Initializing Matter_Relay component with pin %d", pin);

    if (pin != GPIO_NUM_NC) {
        esp_rom_gpio_pad_select_gpio(pin);
        gpio_set_direction(pin, GPIO_MODE_OUTPUT);
    }

    light_config = {};
    light_config.on_off.on_off = initialState;
    light_config.on_off_lighting.start_up_on_off = nullptr;
    endpoint = endpoint::on_off_light::create(getMatterManager()->getNode(), &light_config,
                                              esp_matter::ENDPOINT_FLAG_NONE, this);

    if (!endpoint) {
        ESP_LOGE(TAG_Matter_Relay, "Failed to create endpoint for pin %d", pin);
        return;
    }

    endpoint_id = endpoint::get_id(endpoint);

    ESP_LOGI(TAG_Matter_Relay, "Relay created with endpoint_id %d for pin %d", endpoint_id, pin);
}

void Matter_Relay::postSetup() {
    ESP_LOGI(TAG_Matter_Relay, "Restoring value for relay on pin %d", pin);
    if (pin != GPIO_NUM_NC) {
        gpio_set_level(pin, initialState ? 1 : 0);
    }
    node_t* node = node::get();
    endpoint = endpoint::get(node, endpoint_id);
    cluster = cluster::get(endpoint, OnOff::Id);
    attributePtr = attribute::get(cluster, OnOff::Attributes::OnOff::Id);

    esp_matter_attr_val_t val = esp_matter_invalid(nullptr);
    attribute::get_val(attributePtr, &val);

    setPin(val.val.b);

    ESP_LOGI(TAG_Matter_Relay, "Restored value %d for pin %d", val.val.b, pin);
}

bool Matter_Relay::eventHandler(app_driver_handle_t driver_handle, uint32_t cluster_id, uint32_t attribute_id,
                                esp_matter_attr_val_t* val) {
    if (cluster_id == OnOff::Id) {
        if (attribute_id == OnOff::Attributes::OnOff::Id) {
            if (callback) {
                callback(attribute_id, val);
            }

            ESP_LOGI(TAG_Matter_Relay, "Set pin %d to %d", pin, val->val.b);
            setPin(val->val.b, val);
            return true;
        }
    }

    return false;
}

void Matter_Relay::setPin(const bool on, esp_matter_attr_val_t* val) {
    if (pin == GPIO_NUM_NC) return;
    gpio_set_level(pin, on ? 1 : 0);
}

struct SetStatusTaskArgs {
    uint16_t endpoint_id;
    uint32_t cluster_id;
    uint32_t attribute_id;
    esp_matter_attr_val_t val;
};

static void setStatusTask(void* param) {
    auto* args = static_cast<SetStatusTaskArgs*>(param);

    vTaskDelay(1000 / portTICK_PERIOD_MS); // Delay to ensure Matter state is updated before setting the attribute

    err_t error = esp_matter::attribute::update(args->endpoint_id, args->cluster_id, args->attribute_id, &args->val);
    if (error != ESP_OK)
        ESP_LOGE(TAG_Matter_Relay, "Failed to set Matter state, error: %d", error);
    else
        ESP_LOGI(TAG_Matter_Relay, "Updated Matter state to %d", args->val.val.b);

    delete args;
}

void Matter_Relay::setStatus(bool on) {
    auto* args = new SetStatusTaskArgs();
    args->endpoint_id = endpoint_id;
    args->cluster_id = esp_matter::cluster::get_id(cluster);
    args->attribute_id = attribute::get_id(attributePtr);
    args->val = esp_matter_bool(on);
    //setStatusTask(args);
    //err_t error = esp_matter::attribute::update(args->endpoint_id, args->cluster_id, args->attribute_id, args->val);
    std::thread statusThread(setStatusTask, args);
    statusThread.detach();
}
