#include <gtest/gtest.h> 
#include "vehicle_state.h"
#include <functional>
#include <vector>


TEST(Smoke, BuildRuns)
{
    SUCCEED();
}

TEST(VehicleStateTest, DefaultsAreParkedStoppedAt80Percent)
{
    //Arrange 
    VehicleState state;

    //Assert
    EXPECT_EQ(state.speedKph(), 0);
    EXPECT_EQ(state.gear(), Gear::P);
    EXPECT_EQ(state.batteryPercent(), 80);
}

TEST(VehicleStateTest, SetSpeedAcceptsValidValue)
{
    //Arrange
    VehicleState state;
    int speedToSet = 30;
    

    //Assert
    EXPECT_TRUE(state.setSpeed(speedToSet));
    EXPECT_EQ(state.speedKph(), 30);
}

TEST(VehicleStateTest, SetSpeedAcceptsBoundaries)
{
    //Arrange
    VehicleState state;
    int initialSpeed = 40;
    int lowerBoundarySpeed = 0;
    int higherBoundarySpeed = 250;
    ASSERT_TRUE(state.setSpeed(initialSpeed));

    //Assert
    EXPECT_TRUE(state.setSpeed(lowerBoundarySpeed));
    EXPECT_EQ(state.speedKph(), lowerBoundarySpeed);
    EXPECT_TRUE(state.setSpeed(higherBoundarySpeed));
    EXPECT_EQ(state.speedKph(), higherBoundarySpeed);
}

TEST(VehicleStateTest, SetSpeedRejectsNegative)
{
    //Arrange
    VehicleState state;
    int initialSpeed = 40;
    int negativeSpeed = -1;
    ASSERT_TRUE(state.setSpeed(initialSpeed));

    //Assert
    EXPECT_FALSE(state.setSpeed(negativeSpeed));
    EXPECT_EQ(state.speedKph(), initialSpeed);
}

TEST(VehicleStateTest, SetSpeedRejectsAboveMax)
{
    //Arrange
    VehicleState state;
    int initialSpeed = 40;
    int aboveMax = 251;
    ASSERT_TRUE(state.setSpeed(initialSpeed));

    //Assert
    EXPECT_FALSE(state.setSpeed(aboveMax));
    EXPECT_EQ(state.speedKph(), initialSpeed);
}

TEST(VehicleStateTest, SetBatteryAcceptsBoundaries)
{
    //Arrange
    VehicleState state;
    int lowerBoundaryBattery = 0;
    int higherBoundaryBattery = 100;

    //Assert
    EXPECT_TRUE(state.setBattery(lowerBoundaryBattery));
    EXPECT_EQ(state.batteryPercent(), lowerBoundaryBattery);
    EXPECT_TRUE(state.setBattery(higherBoundaryBattery));
    EXPECT_EQ(state.batteryPercent(), higherBoundaryBattery);
}

TEST(VehicleStateTest, SetBatteryRejectsOutOfRange)
{
    //Arrange
    VehicleState state;
    int initialPercentage = 50;
    int lessThanLower = -1;
    int moreThanHigher = 101;
    ASSERT_TRUE(state.setBattery(initialPercentage));

    //Assert
    EXPECT_FALSE(state.setBattery(lessThanLower));
    EXPECT_EQ(state.batteryPercent(), initialPercentage);
    EXPECT_FALSE(state.setBattery(moreThanHigher));
    EXPECT_EQ(state.batteryPercent(), initialPercentage);

}

TEST(VehicleStateTest, SetGearToDriveWhenStopped)
{
    //Arrange
    VehicleState state;
    Gear gear_d = Gear::D;

    //Assert
    EXPECT_TRUE(state.setGear(gear_d));
    EXPECT_EQ(state.gear(), gear_d);
}

TEST(VehicleStateTest, SetGearToReverseWhenStopped)
{
    //Arrange
    VehicleState state;
    Gear gear_r = Gear::R;

    //Assert
    EXPECT_TRUE(state.setGear(gear_r));
    EXPECT_EQ(state.gear(), gear_r);
}

TEST(VehicleStateTest, SetGearRejectsParkWhileMoving)
{
    //Arrange
    VehicleState state;
    int movingSpeed = 30;
    ASSERT_TRUE(state.setGear(Gear::D));
    ASSERT_TRUE(state.setSpeed(movingSpeed));
    Gear gear_p = Gear::P;

    //Assert
    EXPECT_FALSE(state.setGear(gear_p));
    EXPECT_EQ(state.gear(), Gear::D);
}

TEST(VehicleStateTest, SetGearRejectsReverseWhileMoving)
{
    //Arrange
    VehicleState state;
    int movingSpeed = 30;
    ASSERT_TRUE(state.setGear(Gear::D));
    ASSERT_TRUE(state.setSpeed(movingSpeed));
    Gear gear_r = Gear::R;

    //Assert
    EXPECT_FALSE(state.setGear(gear_r));
    EXPECT_EQ(state.gear(), Gear::D);
}


TEST(VehicleStateTest, SetGearAllowsParkAtThreshold)
{
    //Arrange
    VehicleState state;
    int thresholdSpeed = 5;
    ASSERT_TRUE(state.setGear(Gear::D));
    ASSERT_TRUE(state.setSpeed(thresholdSpeed));
    Gear gear_p = Gear::P;

    //Assert
    EXPECT_TRUE(state.setGear(gear_p));
    EXPECT_EQ(state.gear(), gear_p);
}

TEST(VehicleStateTest, SetGearAllowsReverseAtThreshold)
{
    //Arrange
    VehicleState state;
    int thresholdSpeed = 5;
    ASSERT_TRUE(state.setGear(Gear::D));
    ASSERT_TRUE(state.setSpeed(thresholdSpeed));
    Gear gear_r = Gear::R;

    //Assert
    EXPECT_TRUE(state.setGear(gear_r));
    EXPECT_EQ(state.gear(), gear_r);
}

TEST(VehicleStateTest, SetGearRejectsParkJustAboveThreshold)
{
    //Arrange
    VehicleState state;
    int aboveThresholdSpeed = 6;
    ASSERT_TRUE(state.setGear(Gear::D));
    ASSERT_TRUE(state.setSpeed(aboveThresholdSpeed));
    Gear gear_p = Gear::P;

    //Assert
    EXPECT_FALSE(state.setGear(gear_p));
    EXPECT_EQ(state.gear(), Gear::D);
}

TEST(VehicleStateTest, SetGearRejectsReverseJustAboveThreshold)
{
    //Arrange
    VehicleState state;
    int aboveThresholdSpeed = 6;
    ASSERT_TRUE(state.setGear(Gear::D));
    ASSERT_TRUE(state.setSpeed(aboveThresholdSpeed));
    Gear gear_r = Gear::R;

    //Assert
    EXPECT_FALSE(state.setGear(gear_r));
    EXPECT_EQ(state.gear(), Gear::D);
}

TEST(VehicleStateTest, SetGearAllowsNeutralWhileMoving)
{
    //Arrange
    VehicleState state;
    int movingSpeed = 30;
    ASSERT_TRUE(state.setGear(Gear::D));
    ASSERT_TRUE(state.setSpeed(movingSpeed));
    Gear gear_n = Gear::N;

    //Assert
    EXPECT_TRUE(state.setGear(gear_n));
    EXPECT_EQ(state.gear(), gear_n);
}

TEST(VehicleStateTest, SetGearAllowsDriveWhileMoving)
{
    //Arrange
    VehicleState state;
    int movingSpeed = 30;
    ASSERT_TRUE(state.setGear(Gear::N));
    ASSERT_TRUE(state.setSpeed(movingSpeed));
    Gear gear_d = Gear::D;

    //Assert
    EXPECT_TRUE(state.setGear(gear_d));
    EXPECT_EQ(state.gear(), gear_d);
}

TEST(VehicleStateTest, NotifiesListenerOnSpeedChange)
{
    //Arrange
    VehicleState state;
    std::vector<Field> record;
    state.addListener([&record](Field f) {record.push_back(f);});
    int settingSpeed = 30;

    //Act
    EXPECT_TRUE(state.setSpeed(settingSpeed));

    //Assert
    EXPECT_EQ(record,(std::vector<Field> {Field::Speed}));
} 

TEST(VehicleStateTest, NotifiesCorrectFieldForEachSetter)
{
    //Arrange
    VehicleState state;
    std::vector<Field> record;
    state.addListener([&record](Field f) {record.push_back(f);});
    int settingSpeed = 30;
    int settingBattery = 50;
    Gear settingGear = Gear::D;

    //Act
    EXPECT_TRUE(state.setSpeed(settingSpeed));
    EXPECT_TRUE(state.setBattery(settingBattery));
    EXPECT_TRUE(state.setGear(settingGear));

    //Assert
    EXPECT_EQ(record, (std::vector<Field> {Field::Speed, Field::Battery, Field::Gear}));
}

TEST(VehicleStateTest, DoesNotNotifyWhenValueUnchanged)
{
    //Arrange
    VehicleState state;
    std::vector<Field> record;
    state.addListener([&record](Field f) {record.push_back(f);});
    int settingSpeed = 30;
    int sameSpeed = 30;

    //Act
    EXPECT_TRUE(state.setSpeed(settingSpeed));
    EXPECT_TRUE(state.setSpeed(sameSpeed));

    //Assert
    EXPECT_EQ(record, (std::vector<Field> {Field::Speed}));
}

TEST(VehicleStateTest, DoesNotNotifyOnRejectedSet)
{
    //Arrange
    VehicleState state;
    std::vector<Field> record;
    state.addListener([&record](Field f) {record.push_back(f);});
    int initialSpeed = 30;
    int settingSpeed = -1;

    //Act
    EXPECT_TRUE(state.setSpeed(initialSpeed));
    EXPECT_FALSE(state.setSpeed(settingSpeed));

    //Assert
    EXPECT_EQ(record, (std::vector<Field> {Field::Speed}));
}

TEST(VehicleStateTest, NotifiesAllListeners)
{
    //Arrange
    VehicleState state;
    std::vector<Field> record;
    std::vector<Field> record_2;
    state.addListener([&record](Field f) {record.push_back(f);});
    state.addListener([&record_2](Field f) {record_2.push_back(f);});
    int initialSpeed = 30;

    //Act
    EXPECT_TRUE(state.setSpeed(initialSpeed));

    //Assert
    EXPECT_EQ(record, (std::vector<Field> {Field::Speed}));
    EXPECT_EQ(record_2, (std::vector<Field> {Field::Speed}));
}

TEST(VehicleStateTest, SetGearSameGearAboveThresholdIsNoOp)
{
    //Arrange
    VehicleState state;
    std::vector<Field> record;
    state.addListener([&record](Field f) {record.push_back(f);});
    ASSERT_TRUE(state.setGear(Gear::R));
    ASSERT_TRUE(state.setSpeed(30));

    //Act
    ASSERT_TRUE(state.setGear(Gear::R));

    //Assert
    EXPECT_EQ(state.gear(), Gear::R);
    EXPECT_EQ(record, (std::vector<Field> {Field::Gear, Field::Speed}));
}