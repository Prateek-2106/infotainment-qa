#pragma once
enum class Gear{
    P, 
    R,
    N,
    D
};

class VehicleState{
    public:
    int speedKph() const;
    Gear gear() const;
    int batteryPercent() const;
    bool setSpeed(int kph);
    bool setBattery(int pct);
    bool setGear(Gear gear); 

    private:
    static constexpr int kMaxSpeedKph = 250;
    static constexpr int kMinSpeedKph = 0;
    static constexpr int kMaxBatteryPercent = 100;
    static constexpr int kMinBatteryPercent = 0;
    static constexpr int kMaxParkReverseSpeedKph = 5;
    int speedKph_ = 0;
    Gear gear_ = Gear::P;
    int batteryPercent_ = 80;
};