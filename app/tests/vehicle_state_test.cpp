#include <gtest/gtest.h> 
#include "vehicle_state.h"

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