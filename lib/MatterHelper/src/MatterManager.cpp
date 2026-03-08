//
// Created by Tom Arlt on 18.02.26.
//

#include "MatterManager.hpp"
#include "defines.hpp"

#include "MatterComponent.hpp"

#include <app/server/CommissioningWindowManager.h>
#include <app/server/Server.h>
#include "matter_cbs.hpp"
#include "app/clusters/time-synchronization-server/DefaultTimeSyncDelegate.h"

const char* TAG_MatterManager = "MatterManager";

using namespace esp_matter;
using namespace esp_matter::attribute;
using namespace esp_matter::endpoint;
using namespace chip::app::Clusters;

static MatterManager* instance = nullptr;

MatterManager* MatterManager::getInstance() {
    if (!instance) {
        instance = new MatterManager();
        ESP_LOGI(TAG_MatterManager, "MatterManager created");
    }
    return instance;
}

esp_err_t MatterManager::app_driver_attribute_update(app_driver_handle_t driver_handle, uint16_t endpoint_id,
                                                     uint32_t cluster_id,
                                                     uint32_t attribute_id, esp_matter_attr_val_t* val) {
    ESP_LOGI(TAG_MatterManager, "Attribute update");
    esp_err_t err = ESP_OK;
    bool handled = false;
    for (const auto& component : components) {
        if (component->endpoint_id == endpoint_id) {
            handled |= component->eventHandler(driver_handle, cluster_id, attribute_id, val);
            if (handled) {
                ESP_LOGI(TAG_MatterManager, "Attribute update handled by component with endpoint id: %d", endpoint_id);
                break;
            }
            else {
                ESP_LOGW(TAG_MatterManager, "Attribute update not handled by component with endpoint id: %d",
                         endpoint_id);
            }
        }
    }

    if (!handled) {
        ESP_LOGE(TAG_MatterManager, "Attribute update not handled by any component for endpoint id: %d", endpoint_id);
    }

    return ESP_OK;
}

MatterManager::MatterManager() {}

void MatterManager::init() {
    ESP_LOGI(TAG_MatterManager, "Creating root node");
    /* Create a Matter node and add the mandatory Root Node device type on endpoint 0 */
    esp_matter::node::config_t node_config;
    node = node::create(&node_config, app_attribute_update_cb, app_identification_cb);
    if (!node) {
        ESP_LOGE(TAG_MatterManager, "Matter node creation failed");
    }
    ESP_LOGI(TAG_MatterManager, "Node created");

#if CHIP_DEVICE_CONFIG_ENABLE_THREAD
    /* Set OpenThread platform config */
    esp_openthread_platform_config_t config = {
        .radio_config = ESP_OPENTHREAD_DEFAULT_RADIO_CONFIG(),
        .host_config = ESP_OPENTHREAD_DEFAULT_HOST_CONFIG(),
        .port_config = ESP_OPENTHREAD_DEFAULT_PORT_CONFIG(),
    };
    set_openthread_platform_config(&config);
#endif
}

void MatterManager::initComponents() {
    // init components here and register them with the manager
    ESP_LOGI(TAG_MatterManager, "Initialising components");
    for (auto component : components) {
        component->initComponent();
    }
    ESP_LOGI(TAG_MatterManager, "Initialised %d components", components.size());


    endpoint_t* root_node_ep = endpoint::get_first(node);
    if (root_node_ep == nullptr) {
        ESP_LOGE(TAG_MatterManager, "Failed to find root node endpoint");
        return;
    }

    cluster::time_synchronization::config_t time_sync_cfg;
    static chip::app::Clusters::TimeSynchronization::DefaultTimeSyncDelegate time_sync_delegate;
    time_sync_cfg.delegate = &time_sync_delegate;

    time_sync_cluster = cluster::time_synchronization::create(root_node_ep, &time_sync_cfg,
                                                              CLUSTER_FLAG_CLIENT | CLUSTER_FLAG_SERVER);
    if (time_sync_cluster == nullptr) {
        ESP_LOGE(TAG_MatterManager, "Failed to create time_sync_cluster");
    }
    // Add time synchronization features
    cluster::time_synchronization::feature::time_sync_client::add(time_sync_cluster);
    cluster::time_synchronization::feature::time_zone::add(time_sync_cluster, {});
    cluster::time_synchronization::feature::ntp_client::add(time_sync_cluster, {});
}

void MatterManager::startMatter() {
    esp_err_t err = ESP_OK;

    /* Matter start */
    err = esp_matter::start(app_event_cb);
    if (err != ESP_OK) {
        ESP_LOGE(TAG_MatterManager, "Matter start failed: %d", err);
    }
    else {
        ESP_LOGI(TAG_MatterManager, "Matter started successfully");
    }

    ESP_LOGI(TAG_MatterManager, "Running post setup for components");
    for (auto component : components) {
        component->postSetup();
    }
    ESP_LOGI(TAG_MatterManager, "Completed post setup for components");

    ESP_LOGI(TAG_MatterManager, "List of registered components:");
    for (const auto& component : components) {
        ESP_LOGI(TAG_MatterManager, "\tComponent with endpoint id: %d", component->endpoint_id);
    }
}

void MatterManager::registerComponent(MatterComponent* component) {
    component->matter_manager = this;
    components.push_back(component);
}


uint64_t MatterManager::getCurrentTime() const {
    attribute_t* utc_time = attribute::get(time_sync_cluster, TimeSynchronization::Attributes::UTCTime::Id);
    if (utc_time == nullptr) {
        ESP_LOGI(TAG_MatterManager, "utc_time attribute is null");
    }
    else {
        esp_matter_attr_val_t val = esp_matter_invalid(nullptr);
        attribute::get_val(utc_time, &val);
        ESP_LOGI(TAG_MatterManager, "TIME IS: %lli", val.val.u64);
        return val.val.u64;
    }
    return 0;
}
