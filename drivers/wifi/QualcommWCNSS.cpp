/*
 * Lacika-iOS-18.2
 * Qualcomm WCNSS WLAN driver - platform-independent core
 *
 * Copyright (c) Lacika-iOS-18.2 contributors.
 * SPDX-License-Identifier: GPL-2.0-only
 *
 * This file coordinates a conservative device lifecycle. It is not yet a
 * hardware driver: PlatformOps still needs a verified XNU/hanoip backend.
 */

#include "QualcommWCNSS.hpp"

namespace lacika {
namespace wifi {

QualcommWCNSS::QualcommWCNSS(PlatformOps& platform) noexcept
    : platform_(platform) {
}

QualcommWCNSS::~QualcommWCNSS() {
    stop();
}

Status QualcommWCNSS::probe() {
    if (state_ != State::Detached) {
        return Status::InvalidState;
    }

    DeviceInfo discovered{};
    const Status result = platform_.identify(discovered);
    if (result != Status::Success) {
        state_ = State::Failed;
        return result;
    }

    deviceInfo_ = discovered;
    state_ = State::Probed;
    return Status::Success;
}

Status QualcommWCNSS::initialize() {
    if (state_ != State::Probed) {
        return Status::InvalidState;
    }

    state_ = State::Initializing;

    Status result = platform_.powerOn();
    if (result != Status::Success) {
        state_ = State::Failed;
        return Status::PowerOnFailed;
    }
    powered_ = true;

    FirmwareImage firmware{};
    result = platform_.requestFirmware(firmware);
    if (result != Status::Success ||
        firmware.data == nullptr ||
        firmware.size == 0) {
        platform_.releaseFirmware(firmware);
        unwindInitialization(false, true);
        state_ = State::Failed;
        return Status::FirmwareUnavailable;
    }

    result = platform_.uploadFirmware(firmware);
    platform_.releaseFirmware(firmware);
    if (result != Status::Success) {
        unwindInitialization(false, true);
        state_ = State::Failed;
        return Status::FirmwareUploadFailed;
    }

    result = platform_.startHardware();
    if (result != Status::Success) {
        unwindInitialization(false, true);
        state_ = State::Failed;
        return Status::HardwareStartFailed;
    }

    hardwareStarted_ = true;
    state_ = State::Running;
    return Status::Success;
}

Status QualcommWCNSS::handleInterrupt() {
    if (state_ != State::Running || !hardwareStarted_) {
        return Status::InvalidState;
    }

    return platform_.serviceInterrupt();
}

Status QualcommWCNSS::transmit(const std::uint8_t* data,
                               std::size_t size) {
    if (data == nullptr || size == 0) {
        return Status::InvalidArgument;
    }

    if (state_ != State::Running || !hardwareStarted_) {
        return Status::InvalidState;
    }

    return platform_.transmit(data, size);
}

void QualcommWCNSS::unwindInitialization(bool hardwareStarted,
                                         bool powerEnabled) noexcept {
    if (hardwareStarted) {
        platform_.stopHardware();
    }

    if (powerEnabled) {
        platform_.powerOff();
    }

    hardwareStarted_ = false;
    powered_ = false;
}

void QualcommWCNSS::stop() noexcept {
    if (state_ == State::Detached || state_ == State::Stopping) {
        return;
    }

    state_ = State::Stopping;

    if (hardwareStarted_) {
        platform_.stopHardware();
        hardwareStarted_ = false;
    }

    if (powered_) {
        platform_.powerOff();
        powered_ = false;
    }

    state_ = State::Detached;
}

State QualcommWCNSS::state() const noexcept {
    return state_;
}

const DeviceInfo& QualcommWCNSS::deviceInfo() const noexcept {
    return deviceInfo_;
}

} // namespace wifi
} // namespace lacika
