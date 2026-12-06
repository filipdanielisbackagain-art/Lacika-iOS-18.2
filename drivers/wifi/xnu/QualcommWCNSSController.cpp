/*
 * Lacika-iOS-18.2
 * Qualcomm WCNSS XNU/IOKit adapter skeleton
 *
 * Copyright (c) Lacika-iOS-18.2 contributors.
 * SPDX-License-Identifier: GPL-2.0-only
 *
 * This source is intentionally fail-closed. It must not attach to hardware
 * until a verified hanoip PlatformOps implementation and matching IOKit
 * personality have been added and tested.
 */

#include "QualcommWCNSSController.hpp"

OSDefineMetaClassAndStructors(QualcommWCNSSController, IOService)

bool QualcommWCNSSController::start(IOService* provider) {
    /*
     * Do not call IOService::start() and claim the device yet. There is no
     * verified hardware backend, firmware loader, or device matching data.
     *
     * Returning false leaves the device unclaimed instead of creating the
     * impression that Wi-Fi has initialized.
     *
     * Next implementation steps:
     *  1. Confirm the exact WLAN chipset and its device-tree node.
     *  2. Establish the transport and obtain verified MMIO/IRQ/DMA resources.
     *  3. Implement a concrete PlatformOps backend.
     *  4. Add a narrowly matched IOKit personality.
     *  5. Add lifecycle and failure-path tests.
     */
    (void)provider;
    return false;
}

void QualcommWCNSSController::stop(IOService* provider) {
    /*
     * No resources are acquired by this scaffold. Keep the superclass
     * lifecycle call for the point at which start() is safely implemented.
     */
    IOService::stop(provider);
}
