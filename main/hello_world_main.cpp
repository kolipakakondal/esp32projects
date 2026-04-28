/*
 * SPDX-FileCopyrightText: 2010-2022 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: CC0-1.0
 */

#include <cstdio>
#include <cinttypes>
#include <iostream>
#include <memory>
#include <vector>
#include <algorithm>
#include <string>
#include "sdkconfig.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_chip_info.h"
#include "esp_flash.h"
#include "esp_system.h"

using std::cout;
using std::endl;
using std::shared_ptr;
using std::string;
using std::vector;

class Base {
public:
    virtual ~Base() {}
    virtual string name() = 0;
};

class DerivedA : public Base {
public:
    string name() override
    {
        return "DerivedA";
    }
};

extern "C" void app_main(void)
{
    std::printf("Hello world!\n");
    cout << "C++ runtime check (iostream): hello from ESP-IDF C++" << endl;

    shared_ptr<Base> obj = std::make_shared<DerivedA>();
    vector<int> values = {4, 1, 9, 2, 7};
    std::sort(values.begin(), values.end());
    cout << "C++ libs check: " << obj->name() << ", smallest=" << values.front() << ", largest=" << values.back() << endl;

    /* Print chip information */
    esp_chip_info_t chip_info;
    uint32_t flash_size;
    esp_chip_info(&chip_info);
    std::printf("This is %s chip with %d CPU core(s), %s%s%s%s, ",
                CONFIG_IDF_TARGET,
                chip_info.cores,
                (chip_info.features & CHIP_FEATURE_WIFI_BGN) ? "WiFi/" : "",
                (chip_info.features & CHIP_FEATURE_BT) ? "BT" : "",
                (chip_info.features & CHIP_FEATURE_BLE) ? "BLE" : "",
                (chip_info.features & CHIP_FEATURE_IEEE802154) ? ", 802.15.4 (Zigbee/Thread)" : "");

    unsigned major_rev = chip_info.revision / 100;
    unsigned minor_rev = chip_info.revision % 100;
    std::printf("silicon revision v%d.%d, ", major_rev, minor_rev);
    if(esp_flash_get_size(NULL, &flash_size) != ESP_OK) {
        std::printf("Get flash size failed");
        return;
    }

    std::printf("%" PRIu32 "MB %s flash\n", flash_size / (uint32_t)(1024 * 1024),
                (chip_info.features & CHIP_FEATURE_EMB_FLASH) ? "embedded" : "external");

    std::printf("Minimum free heap size: %" PRIu32 " bytes\n", esp_get_minimum_free_heap_size());

    for (int i = 10; i >= 0; i--) {
        std::printf("Restarting in %d seconds...\n", i);
        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
    std::printf("Restarting now.\n");
    std::fflush(stdout);
    esp_restart();
}
