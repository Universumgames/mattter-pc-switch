#pragma once
#include "../MatterComponent.hpp"

class Matter_Relay : public MatterComponent {
private:
    bool initialState;
    esp_matter::cluster_t *cluster = nullptr;
    esp_matter::attribute_t *attributePtr = nullptr;
    esp_matter::endpoint::on_off_light::config_t light_config = {};

    gpio_num_t pin;
public:
    Matter_Relay(gpio_num_t relayPin, bool initialState = false) : pin(relayPin), initialState(initialState) {}
    void initComponent() override;
    void postSetup() override;
    bool eventHandler(app_driver_handle_t driver_handle, uint32_t cluster_id, uint32_t attribute_id,
        esp_matter_attr_val_t* val) override;

    void setStatus(bool on);
protected:
    virtual void setPin(bool on, esp_matter_attr_val_t* val = nullptr);
};
