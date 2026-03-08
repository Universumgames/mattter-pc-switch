#pragma once
#include "../MatterComponent.hpp"
#include "Matter_Relay.hpp"

class Matter_Relay_Trigger : public Matter_Relay {
private:
    bool adjustMatterState;
public:
    Matter_Relay_Trigger(gpio_num_t pin, bool adjustMatterState) : Matter_Relay(pin, false), adjustMatterState(adjustMatterState) {}
    void setPin(bool on, esp_matter_attr_val_t* val = nullptr) override;

    void setPin(bool on, esp_matter_attr_val_t* val, unsigned durationMs);
};
