#include "signal_receiver.h"

SignalReceiver::SignalReceiver(VehicleState& state) : state_(state) {}


FrameResult SignalReceiver::handleSpeed(const CanFrame& frame) 
{
    if(frame.dlc!=2)
    {
        return FrameResult::BadLength;
    }
    int calculatedSpeed = frame.data[0] + (frame.data[1]*256);
    if(state_.setSpeed(calculatedSpeed))
    {
        return FrameResult::Applied;
    }
    else
    {
        return FrameResult::Rejected;
    }
}

FrameResult SignalReceiver::handleGear(const CanFrame& frame)
{
    if(frame.dlc!=1)
    {
        return FrameResult::BadLength;
    }
    if(frame.data[0]>3)
    {
        return FrameResult::InvalidValue;
    }
    Gear result = Gear::P;
    switch(frame.data[0])
    {
        case 0:
            result = Gear::P;
            break;
        case 1:
            result = Gear::R;
            break;
        case 2:
            result = Gear::N;
            break;
        case 3: 
            result = Gear::D;
            break;
        default:
            return FrameResult::InvalidValue;
    }
    if(state_.setGear(result))
    {
        return FrameResult::Applied;
    }
    else
    {
        return FrameResult::Rejected;
    }
}

FrameResult SignalReceiver::handleBattery(const CanFrame& frame)
{
    if(frame.dlc!=1)
    {
        return FrameResult::BadLength;
    }
    int battery = frame.data[0];
    if(state_.setBattery(battery))
    {
        return FrameResult::Applied;
    }
    else
    {
        return FrameResult::Rejected;
    }
}

FrameResult SignalReceiver::handle(const CanFrame& frame)
{

    switch(frame.id)
    {
        case kSpeedId:
            return handleSpeed(frame);
        case kGearId:
            return handleGear(frame);
        case kBatteryId:
            return handleBattery(frame);
        default:
            return FrameResult::UnknownId;
    }
    
}

