/*
 * SPDX-FileCopyrightText: The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

#include <android-base/logging.h>
#include <android-base/properties.h>
#include <android-base/strings.h>

#include "vendor_init.h"

#include "libinit_utils.h"
#include "libinit_variant.h"

using android::base::GetProperty;

#define PROPERTY_LGE_MODEL "ro.boot.vendor.lge.model.name"
#define PROPERTY_LGE_NFC "ro.boot.vendor.lge.nfc.vendor"

static variant_info_t timelm_info = {
    .brand = "lge",
    .device = "timelm",
    .build_fingerprint = "lge/timelm/timelm:13/TKQ1.220829.002/2318902104908:user/release-keys",
};

static variant_info_t l51a_info = {
    .brand = "lge",
    .device = "l51a",
    .build_fingerprint = "lge/timelm_dcm_jp/L-51A:12/SKQ1.211103.001/231641238fda7:user/release-keys",
};

void init_target_properties() {
    std::string model;
    std::string nfc;
    variant_info_t variant;

    if (GetProperty("ro.boot.vendor.lge.sim_num", "1") == "2") {
        property_override("persist.radio.multisim.config", "dsds");
    }

    nfc = GetProperty(PROPERTY_LGE_NFC, "none");
    if (nfc != "none") {
        property_override("vendor.lge.nfc_vendor", nfc);
    }

    model = GetProperty(PROPERTY_LGE_MODEL, "UNKNOWN");
    if (android::base::StartsWith(model, "L-51A"))
        variant = l51a_info;
    else
        // default to timelm
        variant = timelm_info;

    variant.model = model;
    set_variant_props(variant);
}

void vendor_load_properties() {
    LOG(INFO) << "Loading vendor specific properties";
    init_target_properties();
}
