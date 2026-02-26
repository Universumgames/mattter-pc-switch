//
// Created by Tom Arlt on 18.02.26.
//

#include "Matter_Switch.hpp"

#include "MatterManager.hpp"

using namespace esp_matter;
using namespace esp_matter::endpoint;

Matter_Switch::Matter_Switch(gpio_num_t pin, SwitchType type) : type(type), pin(pin) {}

static void button_press_latching(void* arg, void* data) {
    Matter_Switch* switchPtr = (Matter_Switch*)arg;
}

static void button_press_momentary_press(void* arg, void* data) {
    Matter_Switch* switchPtr = (Matter_Switch*)arg;
}

static void button_press_momentary_release(void* arg, void* data) {
    Matter_Switch* switchPtr = (Matter_Switch*)arg;
}

void Matter_Switch::initComponent() {
    generic_switch::config_t config;
    switch (type) {
    case SwitchType::Latching:
        config.switch_cluster.feature_flags = cluster::switch_cluster::feature::latching_switch::get_id();
        break;
    case SwitchType::Momentary:
        config.switch_cluster.feature_flags = cluster::switch_cluster::feature::momentary_switch::get_id();
        break;
    }

    endpoint = generic_switch::create(getMatterManager()->getNode(), &config, esp_matter::ENDPOINT_FLAG_NONE, nullptr);
    endpoint_id = endpoint::get_id(endpoint);

    switch (type) {
    case SwitchType::Latching:
        iot_button_register_cb(buttonHandle, BUTTON_PRESS_DOWN, nullptr, button_press_latching, this);
        break;
    case SwitchType::Momentary:
        iot_button_register_cb(buttonHandle, BUTTON_PRESS_DOWN, nullptr, button_press_momentary_press, this);
        iot_button_register_cb(buttonHandle, BUTTON_PRESS_UP, nullptr, button_press_momentary_release, this);
        break;
    }
}

void Matter_Switch::postSetup() {}

bool Matter_Switch::eventHandler(app_driver_handle_t driver_handle, uint32_t cluster_id, uint32_t attribute_id,
                                 esp_matter_attr_val_t* val) {
    return false;
}
