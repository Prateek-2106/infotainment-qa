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

    if(pct==batteryPercent_)
    {
        return true;
    }

    if(pct<kMinBatteryPercent || pct>kMaxBatteryPercent)
    {
        return false;
    }

    batteryPercent_ = pct;

    notify(Field::Battery);

    return true;
}

bool VehicleState::setSpeed(int kph)
{

    if(kph == speedKph_)
    {
        return true;
    }

    if(kph<kMinSpeedKph || kph>kMaxSpeedKph)
    {
        return false;
    }

    speedKph_ = kph;

    notify(Field::Speed);

    return true;
}

int VehicleState::speedKph() const{
    return speedKph_;
}

bool VehicleState::setGear(Gear g){
    
    if(g==gear_)
    {
        return true;
    }

    if((g==Gear::P || g==Gear::R)
    && speedKph_>kMaxParkReverseSpeedKph)
    {
        return false;
    }

    gear_ = g;

    notify(Field::Gear);

    return true;
}

void VehicleState::addListener(Listener cb)
{
    listeners_.push_back(cb);
}

void VehicleState::notify(Field f)
{
    for(const Listener& eachListener: listeners_)
    {
        eachListener(f);
    }
}


