#pragma once
#include <soc/gpio_num.h>

#include "../../lib/MatterHelper/src/MatterComponent.hpp"

class Matter_Light : public MatterComponent {
private:
    bool initialState;
    esp_matter::attribute_t *attributePtr = nullptr;

    gpio_num_t pin;

public:
    Matter_Light(gpio_num_t pin, bool initialState = false) : pin(pin), initialState(initialState) {}
    void initComponent() override;

    void postSetup() override;

    bool eventHandler(app_driver_handle_t driver_handle, uint32_t cluster_id, uint32_t attribute_id, esp_matter_attr_val_t* val) override;
};
