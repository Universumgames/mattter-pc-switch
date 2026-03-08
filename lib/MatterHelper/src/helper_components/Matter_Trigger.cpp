#include "Matter_Trigger.hpp"

#include "app-common/zap-generated/attributes/Accessors.h"

#include <esp_matter.h>
#include <esp_matter_attribute_utils.h>

using namespace esp_matter;


void Matter_Relay_Trigger::setPin(bool on, esp_matter_attr_val_t* val) {
    setPin(on, val, 100);
}

void Matter_Relay_Trigger::setPin(bool on, esp_matter_attr_val_t* val, unsigned durationMs) {
    if (!on) return;
    Matter_Relay::setPin(on);
    vTaskDelay(100 / portTICK_PERIOD_MS);
    Matter_Relay::setPin(false);

    if (adjustMatterState)
        setStatus(false);
}
