/*
 * Lacika-iOS-18.2
 * Qualcomm WCNSS WLAN driver - platform-independent core interface
 *
 * Copyright (c) Lacika-iOS-18.2 contributors.
 * SPDX-License-Identifier: GPL-2.0-only
 *
 * IMPORTANT:
 * This is an early driver scaffold, not a working Moto G60 WLAN driver.
 * It deliberately contains no guessed register addresses, interrupt numbers,
 * DMA layout, firmware names, or Qualcomm transport protocol.
 *
 * The XNU/IOKit adapter and the hanoip-specific hardware backend must
 * implement PlatformOps after those hardware details have been verified.
 */

#ifndef LACIKA_QUALCOMM_WCNSS_HPP
#define LACIKA_QUALCOMM_WCNSS_HPP

#include <cstddef>
#include <cstdint>

namespace lacika {
namespace wifi {

enum class Status : std::uint8_t {
    Success = 0,
    InvalidArgument,
    InvalidState,
    DeviceNotFound,
    PowerOnFailed,
    FirmwareUnavailable,
    FirmwareUploadFailed,
    HardwareStartFailed,
    HardwareOperationFailed
};

enum class State : std::uint8_t {
    Detached = 0,
    Probed,
    Initializing,
    Running,
    Stopping,
    Failed
};

/*
 * Values are filled in by the platform backend after probing the real device.
 * Do not populate these with assumptions based only on the Linux driver name.
 */
struct DeviceInfo {
    std::uint32_t vendorId = 0;
    std::uint32_t deviceId = 0;
    std::uint32_t hardwareRevision = 0;
    char description[64] = {};
};

/*
 * Firmware memory is owned by PlatformOps. The driver only borrows the
 * pointer during uploadFirmware(); releaseFirmware() is called afterwards.
 */
struct FirmwareImage {
    const std::uint8_t* data = nullptr;
    std::size_t size = 0;
};

/*
 * Hardware-specific boundary.
 *
 * An eventual XNU adapter will connect these operations to verified IOKit,
 * bus, DMA, interrupt, power-management, and firmware services. This interface
 * does not imply that the Moto G60 uses a particular transport.
 *
 * Calls into Qualcomm hardware must be serialized by the adapter/workloop.
 */
class PlatformOps {
public:
    virtual ~PlatformOps() = default;

    virtual Status identify(DeviceInfo& info) = 0;
    virtual Status powerOn() = 0;
    virtual Status requestFirmware(FirmwareImage& image) = 0;
    virtual Status uploadFirmware(const FirmwareImage& image) = 0;
    virtual void releaseFirmware(FirmwareImage& image) = 0;
    virtual Status startHardware() = 0;
    virtual Status serviceInterrupt() = 0;
    virtual Status transmit(const std::uint8_t* data, std::size_t size) = 0;
    virtual void stopHardware() = 0;
    virtual void powerOff() = 0;
};

/*
 * Common lifecycle and packet-operation coordinator.
 *
 * This class is intentionally independent of IOKit so that its state machine
 * can be reviewed and unit-tested before the XNU adapter exists.
 */
class QualcommWCNSS final {
public:
    explicit QualcommWCNSS(PlatformOps& platform) noexcept;
    ~QualcommWCNSS();

    QualcommWCNSS(const QualcommWCNSS&) = delete;
    QualcommWCNSS& operator=(const QualcommWCNSS&) = delete;

    Status probe();
    Status initialize();
    Status handleInterrupt();
    Status transmit(const std::uint8_t* data, std::size_t size);
    void stop() noexcept;

    State state() const noexcept;
    const DeviceInfo& deviceInfo() const noexcept;

private:
    void unwindInitialization(bool hardwareStarted,
                              bool powerEnabled) noexcept;

    PlatformOps& platform_;
    DeviceInfo deviceInfo_{};
    State state_ = State::Detached;
    bool powered_ = false;
    bool hardwareStarted_ = false;
};

} // namespace wifi
} // namespace lacika

#endif // LACIKA_QUALCOMM_WCNSS_HPP
