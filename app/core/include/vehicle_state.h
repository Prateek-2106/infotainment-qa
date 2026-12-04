#pragma once

#include <functional>
#include <vector>

enum class Gear{
    P, 
    R,
    N,
    D
};

enum class Field
{
    Speed,
    Gear,
    Battery
};



class VehicleState{
    public:
    int speedKph() const;
    Gear gear() const;
    int batteryPercent() const;
    bool setSpeed(int kph);
    bool setBattery(int pct);
    bool setGear(Gear g); 
    using Listener = std::function<void(Field)>;
    void addListener(Listener cb);


    private:
    static constexpr int kMaxSpeedKph = 250;
    static constexpr int kMinSpeedKph = 0;
    static constexpr int kMaxBatteryPercent = 100;
    static constexpr int kMinBatteryPercent = 0;
    static constexpr int kMaxParkReverseSpeedKph = 5;
    int speedKph_ = 0;
    Gear gear_ = Gear::P;
    int batteryPercent_ = 80;
    std::vector<Listener> listeners_;
    void notify(Field f);

};