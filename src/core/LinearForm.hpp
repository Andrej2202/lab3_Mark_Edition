#pragma once
#include <Sequence.hpp>
#include <Algorithms.hpp>
#include <Exceptions.hpp>
#include <algorithm>
#include <concepts>
#include <cstddef>

template<typename Seq, typename T>
concept LinearFormContainer = requires(Seq s, std::size_t idx) {
    { s.GetLength() } -> std::convertible_to<std::size_t>;
};

template <template<typename> class Container, typename T>
//requires LinearFormContainer<Container<T>, T>
class LinearForm {
private:
    Container<T>* coeffs_;

    Container<T>* cloneCoeffs(const Container<T>* src) const;

public:
    LinearForm(Container<T>* coefficients);
    LinearForm(const LinearForm& other);
    LinearForm& operator=(const LinearForm& other);
    ~LinearForm();

    LinearForm operator+(const LinearForm& other) const;
    LinearForm operator-(const LinearForm& other) const;
    LinearForm operator*(const T& scalar) const;
    

    T Evaluate(const Container<T>& args) const;
    T operator()(const Container<T>& args) const;



    const Container<T>& GetCoefficients() const;
    size_t GetArity() const;
};

#include "LinearForm.tpp"