template <template<typename> class Container, typename T>
Container<T>* Vector2D<Container, T>::MakeContainer(T x, T y) {
    auto* c = new Container<T>();
    c->Append(x);
    c->Append(y);
    return c;
}

template <template<typename> class Container, typename T>
Container<T>& Vector2D<Container, T>::GetCoeffsMutable() const {
    return const_cast<Container<T>&>(Base::GetCoefficients());
}

template <template<typename> class Container, typename T>
Vector2D<Container, T>::Vector2D(T x, T y) : Base(MakeContainer(x, y)) {}

template <template<typename> class Container, typename T>
Vector2D<Container, T>::Vector2D(const Vector2D & other) : Base(other) {}

template <template<typename> class Container, typename T>
Vector2D<Container, T> & Vector2D<Container, T>::operator=(const Vector2D & other) {
    if (this != &other) {
        Base::operator=(other);
    }
    return *this;
}

template <template<typename> class Container, typename T>
T Vector2D<Container, T>::GetX() const { 
    return Base::GetCoefficients().Get(0); 
}

template <template<typename> class Container, typename T>
T Vector2D<Container, T>::GetY() const { 
    return Base::GetCoefficients().Get(1); 
}

template <template<typename> class Container, typename T>
void Vector2D<Container, T>::SetX(T x) { 
    GetCoeffsMutable().Set(0, x); 
}

template <template<typename> class Container, typename T>
void Vector2D<Container, T>::SetY(T y) { 
    GetCoeffsMutable().Set(1, y); 
}

template <template<typename> class Container, typename T>
T Vector2D<Container, T>::Norm() const {
    T x = GetX(), y = GetY();
    return std::sqrt(x * x + y * y);
}

template <template<typename> class Container, typename T>
Vector2D<Container, T> Vector2D<Container, T>::Normalize() const {
    T n = Norm();
    if (n == T{}) throw std::runtime_error("Vector2D::Normalize: zero vector");
    return Vector2D(GetX() / n, GetY() / n);
}

template <template<typename> class Container, typename T>
Vector2D<Container, T> Vector2D<Container, T>::Rotate(double angle_rad) const {
    double c = std::cos(angle_rad);
    double s = std::sin(angle_rad);
    return Vector2D(
        static_cast<T>(GetX() * c - GetY() * s),
        static_cast<T>(GetX() * s + GetY() * c)
    );
}

template <template<typename> class Container, typename T>
Vector2D<Container, T> Vector2D<Container, T>::operator+(const Vector2D & rhs) const {
    return Vector2D(GetX() + rhs.GetX(), GetY() + rhs.GetY());
}

template <template<typename> class Container, typename T>
Vector2D<Container, T> Vector2D<Container, T>::operator-(const Vector2D & rhs) const {
    return Vector2D(GetX() - rhs.GetX(), GetY() - rhs.GetY());
}

template <template<typename> class Container, typename T>
Vector2D<Container, T> Vector2D<Container, T>::operator*(T scalar) const {
    return Vector2D(GetX() * scalar, GetY() * scalar);
}

template <template<typename> class Container, typename T>
Vector2D<Container, T> & Vector2D<Container, T>::operator+=(const Vector2D & rhs) {
    SetX(GetX() + rhs.GetX());
    SetY(GetY() + rhs.GetY());
    return *this;
}

template <template<typename> class Container, typename T>
Vector2D<Container, T> & Vector2D<Container, T>::operator-=(const Vector2D & rhs) {
    SetX(GetX() - rhs.GetX());
    SetY(GetY() - rhs.GetY());
    return *this;
}

template <template<typename> class Container, typename T>
Vector2D<Container, T> & Vector2D<Container, T>::operator*=(T scalar) {
    SetX(GetX() * scalar);
    SetY(GetY() * scalar);
    return *this;
}

template <template<typename> class Container, typename T>
const Container<T> & Vector2D<Container, T>::ToSequence() const {
    return Base::GetCoefficients();
}