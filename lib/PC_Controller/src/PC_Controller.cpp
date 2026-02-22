#include "PC_Controller.hpp"

#include <esp_log.h>
#include <stdlib.h>
#include <string.h>

#include <esp_rom_gpio.h>
#include <driver/gpio.h>

#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

PC_Controller::PC_Controller(gpio_num_t switchPin, gpio_num_t activePin) {
    this->switchPin = switchPin;
    this->activePin = activePin;

    esp_rom_gpio_pad_select_gpio(switchPin);
    gpio_set_direction(switchPin, GPIO_MODE_OUTPUT);
    esp_rom_gpio_pad_select_gpio(activePin);
    gpio_set_direction(activePin, GPIO_MODE_INPUT);
}

void PC_Controller::turnOn() {
    if (isOn()) return;
    gpio_set_level(switchPin, 1);
    vTaskDelay(100 / portTICK_PERIOD_MS);
    gpio_set_level(switchPin, 0);
}

void PC_Controller::turnOff() {
    if (!isOn()) return;
    gpio_set_level(switchPin, 1);
    vTaskDelay(1000 / portTICK_PERIOD_MS);
    gpio_set_level(switchPin, 0);
}

bool PC_Controller::isOn() {
    return gpio_get_level(activePin) == 1;
}