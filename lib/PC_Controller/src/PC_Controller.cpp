#include "PC_Controller.hpp"

#include <esp_log.h>
#include <stdlib.h>
#include <string.h>

#include <esp_rom_gpio.h>
#include <driver/gpio.h>

#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

const char* TAG_PC_Controller = "PC_Controller";

static bool interruptInitialized = false;
static xQueueHandle interruptQueue;

static void IRAM_ATTR gpio_interrupt_handle(void* args) {
    xQueueSendFromISR(interruptQueue, &args, NULL);
}

[[noreturn]] void gpio_queue_worker(void* arg) {
    PC_Controller* controller;
    while (true) {
        ESP_LOGI("interrupt_worker", "Waiting for GPIO interrupt...");
        if (xQueueReceive(interruptQueue, &controller, portMAX_DELAY)) {
            controller->updateMatterOnState();
        }
    }
}

void initializeGPIOInterrupt() {
    if (interruptInitialized) return;

    interruptQueue = xQueueCreate(10, sizeof(PC_Controller*));
    xTaskCreate(gpio_queue_worker, "gpio_queue_worker", 2048, nullptr, 10, nullptr);
    interruptInitialized = true;
    gpio_install_isr_service(0);
}

PC_Controller::PC_Controller(gpio_num_t switchPin, gpio_num_t activePin) : Matter_Relay_Trigger(switchPin, false) {
    this->activePin = activePin;

    initializeGPIOInterrupt();

    esp_rom_gpio_pad_select_gpio(activePin);
    gpio_set_direction(activePin, GPIO_MODE_INPUT);
    gpio_pullup_en(activePin);
    gpio_pulldown_dis(activePin);
    gpio_set_intr_type(activePin, GPIO_INTR_ANYEDGE);

    gpio_isr_handler_add(activePin, gpio_interrupt_handle, this);

    // force update of matter state to match pin state at startup
    this->lastOnState = !isOn();
    updateMatterOnState();
}

void PC_Controller::setPin(bool on, esp_matter_attr_val_t* val) {
    if (on) {
        turnOn();
    }
    else {
        //turnOff();
    }
}

void PC_Controller::turnOn() {
    if (isOn()) return;
    Matter_Relay_Trigger::setPin(activePin);
}

void PC_Controller::turnOff() {
    if (!isOn()) return;
    Matter_Relay_Trigger::setPin(activePin);
}

bool PC_Controller::isOn() const {
    return gpio_get_level(activePin) == 0; // using internal pullup and active low signal, so invert the logic here
}

void PC_Controller::updateMatterOnState() {
    bool currentState = isOn();
    if (currentState != lastOnState) {
        setStatus(isOn());
        lastOnState = currentState;
        ESP_LOGI(TAG_PC_Controller, "PC state changed, new state: %d", currentState);
    }
}
