#include "Matter_Trigger.hpp"


void Matter_Relay_Trigger::setPin(bool on) {
    if (!on) return;
    Matter_Relay::setPin(on);
    vTaskDelay(100 / portTICK_PERIOD_MS);
    Matter_Relay::setPin(false);

    // TODO reset matter state to off for switch
}
