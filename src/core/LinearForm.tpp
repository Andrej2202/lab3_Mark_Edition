#pragma region constructors 

template <template <typename> class Container, typename T>
Container<T>* LinearForm<Container, T>::cloneCoeffs(const Container<T>* src) const {
    if (!src) return nullptr;
    auto* cloned = src->Clone();
    auto* result = dynamic_cast<Container<T>*>(cloned); //плоховато...
    if (!result) {
        delete cloned;
        throw InvalidArgumentException("LinearForm", "cloneCoeffs", 
            "Failed to cast cloned Sequence to expected Container type");
    }
    return result;
}

template <template <typename> class Container, typename T>
LinearForm<Container, T>::LinearForm(Container<T>* coefficients) : coeffs_(coefficients) {
    if (!coeffs_) 
        throw InvalidArgumentException("LinearForm", "Constructor", "coefficients pointer is null");
}

template <template <typename> class Container, typename T>
LinearForm<Container, T>::LinearForm(const LinearForm& other) 
    : coeffs_(cloneCoeffs(other.coeffs_)) 
{
    if (!coeffs_) 
        throw InvalidArgumentException("LinearForm", "Copy constructor", "failed to clone coefficients");
}

template <template <typename> class Container, typename T>
LinearForm<Container, T>& LinearForm<Container, T>::operator=(const LinearForm& other) {
    if (this != &other) {
        Container<T>* newCoeffs = cloneCoeffs(other.coeffs_);
        if (!newCoeffs) 
            throw InvalidArgumentException("LinearForm", "operator=", "failed to clone coefficients");
        delete coeffs_;
        coeffs_ = newCoeffs;
    }
    return *this;
}

template <template <typename> class Container, typename T>
LinearForm<Container, T>::~LinearForm() {
    delete coeffs_;
}

#pragma endregion

#pragma region arithmetic

template <template <typename> class Container, typename T>
LinearForm<Container, T> LinearForm<Container, T>::operator+(const LinearForm& other) const {
    if (!coeffs_ || !other.coeffs_) 
        throw InvalidArgumentException("LinearForm", "operator+", "null coefficients");
    
    size_t len = coeffs_->GetLength();
    if (len != other.coeffs_->GetLength())
        throw InvalidArgumentException("LinearForm", "operator+", "dimension mismatch", len, other.coeffs_->GetLength());
    
    
    auto* result = coeffs_->CreateEmpty();
    try {
        for (size_t i = 0; i < len; ++i) {
            T sum = coeffs_->Get(i) + other.coeffs_->Get(i);
            result->Append(sum);
        }
    } catch (...) {
        delete result;
        throw;
    }
    return LinearForm<Container, T>(result);
}

template <template <typename> class Container, typename T>
LinearForm<Container, T> LinearForm<Container, T>::operator-(const LinearForm& other) const {
    if (!coeffs_ || !other.coeffs_) 
        throw InvalidArgumentException("LinearForm", "operator-", "null coefficients");
    
    size_t len = coeffs_->GetLength();
    if (len != other.coeffs_->GetLength())
        throw InvalidArgumentException("LinearForm", "operator-", "dimension mismatch", len, other.coeffs_->GetLength());
    
    auto* result = coeffs_->CreateEmpty();
    try {
        for (size_t i = 0; i < len; ++i) {
            T diff = coeffs_->Get(i) - other.coeffs_->Get(i);
            result->Append(diff);
        }
    } catch (...) {
        delete result;
        throw;
    }
    return LinearForm<Container, T>(result);
}

template <template <typename> class Container, typename T>
LinearForm<Container, T> LinearForm<Container, T>::operator*(const T& scalar) const {
    if (!coeffs_) 
        throw InvalidArgumentException("LinearForm", "operator*", "null coefficients");
    
    auto* result = coeffs_->CreateEmpty();
    try {
        for (size_t i = 0; i < coeffs_->GetLength(); ++i) {
            result->Append(coeffs_->Get(i) * scalar);
        }
    } catch (...) {
        delete result;
        throw;
    }
    return LinearForm<Container, T>(result);
}

#pragma endregion

#pragma region evaluation

template <template <typename> class Container, typename T>
T LinearForm<Container, T>::Evaluate(const Container<T>& args) const {
    if (!coeffs_) 
        throw InvalidArgumentException("LinearForm", "Evaluate", "null coefficients");
    
    size_t n = coeffs_->GetLength();
    size_t m = args.GetLength();
    
    if (n == 0) 
        throw InvalidArgumentException("LinearForm", "Evaluate", "empty coefficients");
    if (n - 1 != m)
        throw InvalidArgumentException("LinearForm", "Evaluate", "argument count mismatch", n - 1, m);
    
    T result = coeffs_->Get(0);
    for (size_t i = 1; i < n; ++i) {
        result = result + coeffs_->Get(i) * args.Get(i - 1);
    }
    return result;
}

template <template <typename> class Container, typename T>
T LinearForm<Container, T>::operator()(const Container<T>& args) const {
    return Evaluate(args);
}

#pragma endregion

#pragma region accessors

template <template <typename> class Container, typename T>
const Container<T>& LinearForm<Container, T>::GetCoefficients() const { 
    if (!coeffs_) 
        throw InvalidArgumentException("LinearForm", "GetCoefficients", "null coefficients");
    return *coeffs_; 
}

template <template <typename> class Container, typename T>
size_t LinearForm<Container, T>::GetArity() const { 
    if (!coeffs_) 
        throw InvalidArgumentException("LinearForm", "GetArity", "null coefficients");
    return coeffs_->GetLength() - 1;
}

#pragma endregion