#pragma once
#include "MatterComponent.hpp"

#include <iot_button.h>

class Matter_Switch : public MatterComponent {
public:
    enum SwitchType {
        Latching,
        Momentary
    };
protected:
    gpio_num_t pin;
    SwitchType type;
    bool lastState = false;
    button_handle_t buttonHandle = nullptr;
public:
    Matter_Switch(gpio_num_t pin, SwitchType type = SwitchType::Momentary);
    void initComponent() override;
    void postSetup() override;
    bool eventHandler(app_driver_handle_t driver_handle, uint32_t cluster_id, uint32_t attribute_id,
        esp_matter_attr_val_t* val) override;
};
