#include <gtest/gtest.h> 
#include "signal_receiver.h"
#include <initializer_list>
#include <cassert>

namespace{
CanFrame makeFrame(std::uint32_t id, std::initializer_list<std::uint8_t> bytes)
{   
    CanFrame result;
    assert(bytes.size() <= 8);
    result.dlc = static_cast<std::uint8_t>(bytes.size());
    result.id = id;
    std::size_t i=0;
    for(std::uint8_t byte : bytes) 
    {
        result.data[i] = byte;
        i++;
    }
    return result;
}
}

TEST(SignalReceiverTest, AppliesValidSpeed)
{
    //Arrange
    VehicleState state;
    SignalReceiver receiver(state);
    CanFrame frame = makeFrame(0x100, {30,0});

    //Assert
    EXPECT_EQ(receiver.handle(frame), FrameResult::Applied);
    EXPECT_EQ(state.speedKph(), 30);
}

TEST(SignalReceiverTest, DecodesSpeedLittleEndian)
{
    //Arrange
    VehicleState state;
    SignalReceiver receiver(state);
    CanFrame frame = makeFrame(0x100, {1,0});

    //Assert

    // {1,0} = 1 little-endian, 256 if decoded big-endian

    EXPECT_EQ(receiver.handle(frame), FrameResult::Applied);
    EXPECT_EQ(state.speedKph(), 1);
}

TEST(SignalReceiverTest, RejectsSpeedAboveMax)
{
    //Arrange
    VehicleState state;
    SignalReceiver receiver(state);
    CanFrame frame = makeFrame(0x100, {251,0});

    ASSERT_TRUE(state.setSpeed(40));

    //Assert
    EXPECT_EQ(receiver.handle(frame), FrameResult::Rejected);
    EXPECT_EQ(state.speedKph(), 40);
}

TEST(SignalReceiverTest, RejectsSpeedWrongLength)
{
    //Arrange
    VehicleState state;
    SignalReceiver receiver(state);
    CanFrame frame = makeFrame(0x100, {30});

    ASSERT_TRUE(state.setSpeed(40));

    //Assert
    EXPECT_EQ(receiver.handle(frame), FrameResult::BadLength);
    EXPECT_EQ(state.speedKph(), 40);
}

TEST(SignalReceiverTest, AppliesGearDrive)
{
    //Arrange
    VehicleState state;
    SignalReceiver receiver(state);
    CanFrame frame = makeFrame(0x101, {3});

    ASSERT_TRUE(state.setGear(Gear::N));

    //Assert
    EXPECT_EQ(receiver.handle(frame), FrameResult::Applied);
    EXPECT_EQ(state.gear(), Gear::D);
}

TEST(SignalReceiverTest, RejectsInvalidGearValue)
{
    //Arrange
    VehicleState state;
    SignalReceiver receiver(state);
    CanFrame frame = makeFrame(0x101, {7});

    ASSERT_TRUE(state.setGear(Gear::N));

    //Assert
    EXPECT_EQ(receiver.handle(frame), FrameResult::InvalidValue);
    EXPECT_EQ(state.gear(), Gear::N);
}

TEST(SignalReceiverTest, GearRefusedByInterlock)
{
    //Arrange
    VehicleState state;
    SignalReceiver receiver(state);
    CanFrame frame = makeFrame(0x101, {0});

    ASSERT_TRUE(state.setGear(Gear::D));
    ASSERT_TRUE(state.setSpeed(30));

    //Assert
    EXPECT_EQ(receiver.handle(frame), FrameResult::Rejected);
    EXPECT_EQ(state.gear(), Gear::D);
}

TEST(SignalReceiverTest, RejectsGearWrongLength)
{
    //Arrange
    VehicleState state;
    SignalReceiver receiver(state);
    CanFrame frame = makeFrame(0x101, {3, 0});

    ASSERT_TRUE(state.setGear(Gear::N));

    //Assert
    EXPECT_EQ(receiver.handle(frame), FrameResult::BadLength);
    EXPECT_EQ(state.gear(), Gear::N);
}

TEST(SignalReceiverTest, AppliesBattery)
{
    //Arrange
    VehicleState state;
    SignalReceiver receiver(state);
    CanFrame frame = makeFrame(0x102, {55});

    ASSERT_TRUE(state.setBattery(40));

    //Assert
    EXPECT_EQ(receiver.handle(frame), FrameResult::Applied);
    EXPECT_EQ(state.batteryPercent(), 55);
}

TEST(SignalReceiverTest, BatteryAboveMaxRejected)
{
    //Arrange
    VehicleState state;
    SignalReceiver receiver(state);
    CanFrame frame = makeFrame(0x102, {101});

    ASSERT_TRUE(state.setBattery(40));

    //Assert
    EXPECT_EQ(receiver.handle(frame), FrameResult::Rejected);
    EXPECT_EQ(state.batteryPercent(), 40);
}

TEST(SignalReceiverTest, RejectsBatteryWrongLength)
{
    //Arrange
    VehicleState state;
    SignalReceiver receiver(state);
    CanFrame frame = makeFrame(0x102, {});

    ASSERT_TRUE(state.setBattery(40));

    //Assert
    EXPECT_EQ(receiver.handle(frame), FrameResult::BadLength);
    EXPECT_EQ(state.batteryPercent(), 40);
}

TEST(SignalReceiverTest, IgnoresUnknownId)
{
    //Arrange
    VehicleState state;
    SignalReceiver receiver(state);
    CanFrame frame = makeFrame(0x200, {1,2});

    ASSERT_TRUE(state.setBattery(40));
    ASSERT_TRUE(state.setGear(Gear::D));
    ASSERT_TRUE(state.setSpeed(30));

    //Assert
    EXPECT_EQ(receiver.handle(frame), FrameResult::UnknownId);
    EXPECT_EQ(state.batteryPercent(), 40);
    EXPECT_EQ(state.speedKph(), 30);
    EXPECT_EQ(state.gear(), Gear::D);
}

TEST(SignalReceiverTest, RejectsGearByteJustAboveMax)
{
    //Arrange
    VehicleState state;
    SignalReceiver receiver(state);
    CanFrame frame = makeFrame(0x101, {4});

    ASSERT_TRUE(state.setGear(Gear::N));

    //Assert
    EXPECT_EQ(receiver.handle(frame), FrameResult::InvalidValue);
    EXPECT_EQ(state.gear(), Gear::N);
}
