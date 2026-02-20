#pragma once
#include "esp_matter_endpoint.h"
#include "defines.hpp"

class MatterManager;

class MatterComponent {
public:
    virtual ~MatterComponent() = default;

    virtual void initComponent() = 0;

    virtual void postSetup() {};

    virtual bool eventHandler(app_driver_handle_t driver_handle, uint32_t cluster_id,
                                      uint32_t attribute_id, esp_matter_attr_val_t *val) {
        return true;
    };

    void addCallback(const std::function<void(uint32_t attribute_id, esp_matter_attr_val_t *val)>& callbackFn) {
        this->callback = callbackFn;
    }
protected:
    esp_matter::endpoint_t *endpoint = nullptr;
    uint16_t endpoint_id = 0;
    std::function<void(uint32_t attribute_id, esp_matter_attr_val_t *val)> callback;

    [[nodiscard]] MatterManager* getMatterManager() const {
        return matter_manager;
    }

private:
    MatterManager *matter_manager = nullptr;
    friend class MatterManager;
};