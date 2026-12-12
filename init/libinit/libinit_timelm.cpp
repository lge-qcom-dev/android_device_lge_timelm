/*
 * SPDX-FileCopyrightText: The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

#include "vendor_init.h"

#include "include/libinit_dalvik_heap.h"
#include "include/libinit_utils.h"
#include "include/libinit_variant.h"

#include <string>
#include <vector>

#include <android-base/logging.h>
#include <android-base/properties.h>

using android::base::GetProperty;

void init_target_properties() {
    std::string model = GetProperty("ro.boot.vendor.lge.product.model", "UNKNOWN");
    if (model.empty()) {
        model = "UNKNOWN";
    }

    if (GetProperty("ro.boot.vendor.lge.sim_num", "") == "2") {
        property_override("persist.radio.multisim.config", "dsds");
    }

    const std::string hardware_revision = GetProperty("ro.boot.vendor.lge.hw.revision", "");
    if (!hardware_revision.empty()) {
        property_override("ro.boot.hardware.revision", hardware_revision);
    }

    const std::string nfc_vendor = GetProperty("ro.boot.vendor.lge.nfc.vendor", "");
    if (!nfc_vendor.empty()) {
        property_override("vendor.lge.nfc_vendor", nfc_vendor);
    }

    variant_info variant;
    variant.brand = "lge";
    variant.device = "timelm";
    variant.marketname = model;
    variant.model = model;
    variant.build_fingerprint = GetProperty("ro.build.fingerprint", "");
    variant.nfc = false;
    const std::vector<variant_info> variants = {variant};
    search_variant(variants);

    set_dalvik_heap();
}

void vendor_load_properties() {
    LOG(INFO) << "Loading vendor specific properties";
    init_target_properties();
}
