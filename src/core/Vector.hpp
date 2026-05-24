#pragma once
#include "LinearForm.hpp"
#include <cmath>
#include <stdexcept>

template <template<typename> class Container, typename T>
class Vector2D : public LinearForm<Container, T> {
private:
    using Base = LinearForm<Container, T>;
    
    static Container<T>* MakeContainer(T x, T y);
    Container<T>& GetCoeffsMutable() const;

public:
    Vector2D(T x = T{}, T y = T{});
    Vector2D(const Vector2D & other);
    Vector2D & operator=(const Vector2D & other);
    ~Vector2D() = default;

    T GetX() const;
    T GetY() const;
    void SetX(T x);
    void SetY(T y);

    T Norm() const;
    Vector2D Normalize() const;
    Vector2D Rotate(double angle_rad) const;

    Vector2D operator+(const Vector2D & rhs) const;
    Vector2D operator-(const Vector2D & rhs) const;
    Vector2D operator*(T scalar) const;

    Vector2D & operator+=(const Vector2D & rhs);
    Vector2D & operator-=(const Vector2D & rhs);
    Vector2D & operator*=(T scalar);

    const Container<T> & ToSequence() const;
};

#include "Vector.tpp"