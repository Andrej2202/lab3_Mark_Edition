#include <gtest/gtest.h>
#include <cmath>
#include <stdexcept>
#include "Vector.hpp"
#include "LinearForm.hpp"
#include "MutableArraySequence.hpp"
#include "MutableListSequence.hpp"

class Vector2DTest : public ::testing::Test {
protected:
    const double PI = std::acos(-1.0);
};



TEST_F(Vector2DTest, ConstructionAndAccessors_Array) {
    Vector2D<MutableArraySequence, double> v(3.0, 4.0);
    EXPECT_DOUBLE_EQ(v.GetX(), 3.0);
    EXPECT_DOUBLE_EQ(v.GetY(), 4.0);
    
    v.SetX(5.0);
    v.SetY(12.0);
    EXPECT_DOUBLE_EQ(v.GetX(), 5.0);
    EXPECT_DOUBLE_EQ(v.GetY(), 12.0);
}

TEST_F(Vector2DTest, ConstructionAndAccessors_List) {
    Vector2D<MutableListSequence, double> v(-1.5, 2.5);
    EXPECT_DOUBLE_EQ(v.GetX(), -1.5);
    EXPECT_DOUBLE_EQ(v.GetY(), 2.5);
    
    v.SetX(0.0);
    EXPECT_DOUBLE_EQ(v.GetX(), 0.0);
}


TEST_F(Vector2DTest, Norm) {
    Vector2D<MutableArraySequence, double> v(3.0, 4.0);
    EXPECT_NEAR(v.Norm(), 5.0, 1e-9);
    
    Vector2D<MutableListSequence, double> v2(1.0, 1.0);
    EXPECT_NEAR(v2.Norm(), std::sqrt(2.0), 1e-9);
}

TEST_F(Vector2DTest, Normalize) {
    Vector2D<MutableArraySequence, double> v(3.0, 4.0);
    auto nv = v.Normalize();
    EXPECT_NEAR(nv.Norm(), 1.0, 1e-9);
    EXPECT_NEAR(nv.GetX(), 0.6, 1e-9);
    EXPECT_NEAR(nv.GetY(), 0.8, 1e-9);
    
    EXPECT_DOUBLE_EQ(v.GetX(), 3.0);
    EXPECT_DOUBLE_EQ(v.GetY(), 4.0);
}

TEST_F(Vector2DTest, NormalizeZeroVectorThrows) {
    Vector2D<MutableListSequence, double> v(0.0, 0.0);
    EXPECT_THROW(v.Normalize(), std::runtime_error);
}


TEST_F(Vector2DTest, Rotate_90Degrees) {
    Vector2D<MutableArraySequence, double> v(1.0, 0.0);
    auto r = v.Rotate(PI / 2.0);
    EXPECT_NEAR(r.GetX(), 0.0, 1e-9);
    EXPECT_NEAR(r.GetY(), 1.0, 1e-9);
}

TEST_F(Vector2DTest, Rotate_180Degrees) {
    Vector2D<MutableArraySequence, double> v(5.0, 3.0);
    auto r = v.Rotate(PI);
    EXPECT_NEAR(r.GetX(), -5.0, 1e-9);
    EXPECT_NEAR(r.GetY(), -3.0, 1e-9);
}

TEST_F(Vector2DTest, Rotate_Arbitrary) {
    Vector2D<MutableListSequence, double> v(7.0, -2.0);
    auto r = v.Rotate(0.0);
    EXPECT_NEAR(r.GetX(), 7.0, 1e-9);
    EXPECT_NEAR(r.GetY(), -2.0, 1e-9);
}


TEST_F(Vector2DTest, AdditionAndSubtraction) {
    Vector2D<MutableArraySequence, double> a(1.0, 2.0), b(3.0, 4.0);
    auto sum = a + b;
    EXPECT_DOUBLE_EQ(sum.GetX(), 4.0);
    EXPECT_DOUBLE_EQ(sum.GetY(), 6.0);
    
    auto diff = b - a;
    EXPECT_DOUBLE_EQ(diff.GetX(), 2.0);
    EXPECT_DOUBLE_EQ(diff.GetY(), 2.0);
}

TEST_F(Vector2DTest, ScalarMultiplication) {
    Vector2D<MutableListSequence, double> a(2.0, -3.0);
    auto scaled = a * 2.5;
    EXPECT_DOUBLE_EQ(scaled.GetX(), 5.0);
    EXPECT_DOUBLE_EQ(scaled.GetY(), -7.5);
}

TEST_F(Vector2DTest, CompoundOperators) {
    Vector2D<MutableArraySequence, double> a(1.0, 1.0), b(2.0, 3.0);
    a += b;
    EXPECT_DOUBLE_EQ(a.GetX(), 3.0);
    EXPECT_DOUBLE_EQ(a.GetY(), 4.0);
    
    a -= b;
    EXPECT_DOUBLE_EQ(a.GetX(), 1.0);
    EXPECT_DOUBLE_EQ(a.GetY(), 1.0);
    
    a *= 3.0;
    EXPECT_DOUBLE_EQ(a.GetX(), 3.0);
    EXPECT_DOUBLE_EQ(a.GetY(), 3.0);
}


TEST_F(Vector2DTest, LinearFormProjection) {
    Vector2D<MutableArraySequence, double> v(5.5, 7.2);

    
    auto* cx = new MutableArraySequence<double>();
    cx->Append(0.0); 
    cx->Append(1.0); 
    cx->Append(0.0);
    LinearForm<MutableArraySequence, double> Lx(cx);

    
    auto* cy = new MutableArraySequence<double>();
    cy->Append(0.0); 
    cy->Append(0.0); 
    cy->Append(1.0);
    LinearForm<MutableArraySequence, double> Ly(cy);

    double x = Lx.Evaluate(v.ToSequence());
    double y = Ly.Evaluate(v.ToSequence());

    EXPECT_NEAR(x, 5.5, 1e-9);
    EXPECT_NEAR(y, 7.2, 1e-9);
}


TEST_F(Vector2DTest, DeepCopySemantics) {
    Vector2D<MutableListSequence, double> original(10.0, 20.0);
    Vector2D<MutableListSequence, double> copy(original);
    
    copy.SetX(99.0);
    EXPECT_DOUBLE_EQ(original.GetX(), 10.0);
    EXPECT_DOUBLE_EQ(copy.GetX(), 99.0);
    
    Vector2D<MutableListSequence, double> assigned(0.0, 0.0);
    assigned = original;
    assigned.SetY(-5.0);
    EXPECT_DOUBLE_EQ(original.GetY(), 20.0);
}