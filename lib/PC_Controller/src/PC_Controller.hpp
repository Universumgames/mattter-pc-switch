#pragma once
#include <soc/gpio_num.h>

#include "helper_components/Matter_Trigger.hpp"

class PC_Controller : public Matter_Relay_Trigger {
public:
    PC_Controller(gpio_num_t switchPin, gpio_num_t activePin);

    void setPin(bool on, esp_matter_attr_val_t* val) override;

    void turnOn();

    void turnOff();

    bool isOn() const;

    void updateMatterOnState();
private:
    gpio_num_t activePin;
    bool lastOnState = false;
    time_t lastStateChangeTime = 0;
};
