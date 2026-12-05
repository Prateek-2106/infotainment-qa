#pragma once

#include "can_frame.h"
#include "vehicle_state.h"

enum class FrameResult
{
    Applied,
    UnknownId,
    BadLength,
    InvalidValue,
    Rejected
};

class SignalReceiver
{
    public:
    explicit SignalReceiver(VehicleState& state);
    FrameResult handle(const CanFrame& frame);

    private:
    static constexpr std::uint32_t kSpeedId = 0x100;
    static constexpr std::uint32_t kGearId = 0x101;
    static constexpr std::uint32_t kBatteryId = 0x102;
    VehicleState& state;
};