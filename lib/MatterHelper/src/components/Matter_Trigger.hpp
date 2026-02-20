#pragma once
#include "../MatterComponent.hpp"
#include "Matter_Relay.hpp"

class Matter_Relay_Trigger : public Matter_Relay {
private:
public:
    Matter_Relay_Trigger(gpio_num_t pin) : Matter_Relay(pin, false) {}
    void setPin(bool on) override;
};
