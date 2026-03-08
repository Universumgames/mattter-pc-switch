#pragma once

#include <esp_err.h>
#include <esp_log.h>
#include <nvs_flash.h>

#include <esp_matter.h>
#include <esp_matter_console.h>
#include <esp_matter_ota.h>

#include "esp_matter_data_model.h"

#if CHIP_DEVICE_CONFIG_ENABLE_THREAD
#include <platform/ESP32/OpenthreadLauncher.h>
#endif

#include <app/server/Server.h>

#include "defines.hpp"

class MatterComponent;


class MatterManager {
private:
    MatterManager();

public:
    static MatterManager* getInstance();

    void init();

    void initComponents();

    void startMatter();

    void registerComponent(MatterComponent* component);

    [[nodiscard]] esp_matter::node_t* getNode() const {
        return node;
    }

    uint64_t getCurrentTime() const;

protected:
    friend class MatterComponent;

private:
    esp_matter::node_t* node = nullptr;

    std::vector<MatterComponent*> components;

    esp_matter::cluster_t* time_sync_cluster = nullptr;


public:
    /** Driver Update
 *
 * This API should be called to update the driver for the attribute being updated.
 * This is usually called from the common `app_attribute_update_cb()`.
 *
 * @param[in] endpoint_id Endpoint ID of the attribute.
 * @param[in] cluster_id Cluster ID of the attribute.
 * @param[in] attribute_id Attribute ID of the attribute.
 * @param[in] val Pointer to `esp_matter_attr_val_t`. Use appropriate elements as per the value type.
 *
 * @return ESP_OK on success.
 * @return error in case of failure.
 */
    esp_err_t app_driver_attribute_update(app_driver_handle_t driver_handle, uint16_t endpoint_id, uint32_t cluster_id,
                                          uint32_t attribute_id, esp_matter_attr_val_t* val);
};
