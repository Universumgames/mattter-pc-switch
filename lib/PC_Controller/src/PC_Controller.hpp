#pragma once
#include <soc/gpio_num.h>

class PC_Controller {
public:
    PC_Controller(gpio_num_t switchPin, gpio_num_t activePin);

    void turnOn();

    void turnOff();

    bool isOn();

private:
    gpio_num_t switchPin;
    gpio_num_t activePin;
};
