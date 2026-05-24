#include <gtest/gtest.h>
#include <cmath>
#include <stdexcept>
#include "BallisticSimulator.hpp"
#include "MutableArraySequence.hpp"
#include "MutableListSequence.hpp"

class BallisticSimulatorTest : public ::testing::Test {
protected:
    const double PI = std::acos(-1.0);
    const double G = 9.81;
    const double RANGE_EPS = 0.5;
};

TEST_F(BallisticSimulatorTest, Constructor_InvalidParams_Throws) {
    EXPECT_THROW((BallisticSimulator<MutableArraySequence, double>(1.0, 0.0, 10.0, 10.0, 20.0, 0.01)), InvalidArgumentException);
    EXPECT_THROW((BallisticSimulator<MutableArraySequence, double>(1.0, 0.2, 0.0, 10.0, 20.0, 0.01)), InvalidArgumentException);
    EXPECT_THROW((BallisticSimulator<MutableArraySequence, double>(1.0, 0.2, 10.0, 20.0, 10.0, 0.0)), InvalidArgumentException);
    //EXPECT_THROW((BallisticSimulator<MutableArraySequence, double>(1.0, 0.2, 10.0, 30.0, 10.0, 0.01)), InvalidArgumentException);
}

TEST_F(BallisticSimulatorTest, Run_HitsInterval) {
    double m = 2.0, k = 0.15, v0 = 15.0, dt = 0.005;
    double x1 = 11.5, x2 = 12.5;
    BallisticSimulator<MutableArraySequence, double> sim(m, k, v0, x1, x2, dt, 9.81, 1e-4, 100000, 60);

    auto report = sim.Run();
    EXPECT_TRUE(report.success) << "Дихотомия должна найти угол для попадания в [x1, x2]";
    EXPECT_GE(report.final_x, x1) << "Попадание должно быть >= x1";
    EXPECT_LE(report.final_x, x2) << "Попадание должно быть <= x2";
    EXPECT_GT(report.optimal_angle_rad, 0.0);
    EXPECT_LT(report.optimal_angle_rad, PI / 2.0);
}

TEST_F(BallisticSimulatorTest, Run_UnreachableInterval) {
    double m = 1.0, k = 0.8, v0 = 5.0, dt = 0.001;
    double x1 = 200.0, x2 = 300.0;
    BallisticSimulator<MutableArraySequence, double> sim(m, k, v0, x1, x2, dt);

    auto report = sim.Run();
    EXPECT_FALSE(report.success) << "При недостижимом отрезке success должен быть false";
    EXPECT_LT(report.final_x, x1) << "Дальность не должна превышать физический максимум";
}

TEST_F(BallisticSimulatorTest, Run_PolymorphicContainer) {
    double m = 1.5, k = 0.25, v0 = 12.0, dt = 0.005;
    double x1 = 7.5, x2 = 8.5;
    BallisticSimulator<MutableListSequence, double> sim(m, k, v0, x1, x2, dt);

    auto report = sim.Run();
    EXPECT_TRUE(report.success);
    EXPECT_GE(report.final_x, x1);
    EXPECT_LE(report.final_x, x2);
}