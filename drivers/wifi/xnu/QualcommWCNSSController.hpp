/*
 * Lacika-iOS-18.2
 * Qualcomm WCNSS XNU/IOKit adapter declaration
 *
 * Copyright (c) Lacika-iOS-18.2 contributors.
 * SPDX-License-Identifier: GPL-2.0-only
 *
 * DEVELOPMENT SCAFFOLD ONLY.
 * No matching personality, hardware backend, firmware protocol, or device
 * resources have been verified. The implementation intentionally refuses
 * to start until those pieces exist.
 */

#ifndef LACIKA_QUALCOMM_WCNSS_CONTROLLER_HPP
#define LACIKA_QUALCOMM_WCNSS_CONTROLLER_HPP

#include <IOKit/IOService.h>

/*
 * Keep the common driver core separate from IOKit. The adapter will own the
 * platform-specific implementation of PlatformOps once the hanoip hardware
 * interface has been established.
 */
namespace lacika {
namespace wifi {
class QualcommWCNSS;
}
}

class QualcommWCNSSController : public IOService {
    OSDeclareDefaultStructors(QualcommWCNSSController)

public:
    bool start(IOService* provider) override;
    void stop(IOService* provider) override;

private:
    /*
     * Not instantiated yet: a concrete PlatformOps backend must be written
     * only after bus, power, interrupt, DMA, and firmware details are known.
     */
    lacika::wifi::QualcommWCNSS* driverCore_ = nullptr;
};

#endif // LACIKA_QUALCOMM_WCNSS_CONTROLLER_HPP
