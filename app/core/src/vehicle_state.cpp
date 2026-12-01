#include "vehicle_state.h"

int VehicleState::batteryPercent() const
{
    return batteryPercent_;
}

Gear VehicleState::gear() const{
    return gear_;
}

bool VehicleState::setBattery(int pct)
{
    if(pct<kMinBatteryPercent || pct>kMaxBatteryPercent)
    {
        return false;
    }
    batteryPercent_ = pct;
    return true;
}

bool VehicleState::setSpeed(int kph)
{
    if(kph<kMinSpeedKph || kph>kMaxSpeedKph)
    {
        return false;
    }
    speedKph_ = kph;
    return true;
}

int VehicleState::speedKph() const{
    return speedKph_;
}

bool VehicleState::setGear(Gear gear){
    if((gear==Gear::P || gear==Gear::R)
    && speedKph_>kMaxParkReverseSpeedKph)
    {
        return false;
    }
    gear_ = gear;
    return true;
}
