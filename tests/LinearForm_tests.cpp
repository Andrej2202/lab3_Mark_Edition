#include <gtest/gtest.h>
#include <cmath>
#include <sstream>
#include <string>
#include <typeinfo>
#include <iomanip>
#include "LinearForm.hpp"
#include "Sequence.hpp"
#include "MutableArraySequence.hpp"
#include "MutableListSequence.hpp"

class ComplexNumber {
public:
    double re, im;

    ComplexNumber() : re(0.0), im(0.0) {}
    ComplexNumber(double r, double i) : re(r), im(i) {}

    ComplexNumber operator+(const ComplexNumber& other) const {
        return {re + other.re, im + other.im};
    }
    ComplexNumber operator-(const ComplexNumber& other) const {
        return {re - other.re, im - other.im};
    }
    ComplexNumber operator*(const ComplexNumber& other) const {
        return {re * other.re - im * other.im, re * other.im + im * other.re};
    }
    ComplexNumber& operator+=(const ComplexNumber& other) {
        re += other.re; im += other.im; return *this;
    }
    ComplexNumber& operator-=(const ComplexNumber& other) {
        re -= other.re; im -= other.im; return *this;
    }
    ComplexNumber& operator*=(const ComplexNumber& other) {
        double nr = re * other.re - im * other.im;
        double ni = re * other.im + im * other.re;
        re = nr; im = ni; return *this;
    }

    bool operator==(const ComplexNumber& other) const {
        constexpr double eps = 1e-9;
        return std::abs(re - other.re) < eps && std::abs(im - other.im) < eps;
    }
    bool operator!=(const ComplexNumber& other) const { return !(*this == other); }
};

std::ostream& operator<<(std::ostream& os, const ComplexNumber& c) {
    os << std::fixed << std::setprecision(2) 
       << "(" << c.re << (c.im >= 0.0 ? "+" : "") << c.im << "i)";
    return os;
}


template <typename T>
std::string FormatSequence(const Sequence<T>& seq) {
    std::ostringstream oss;
    oss << "[";
    for (size_t i = 0; i < seq.GetLength(); ++i) {
        oss << seq.Get(i);
        if (i + 1 < seq.GetLength()) oss << ", ";
    }
    oss << "]";
    return oss.str();
}

template <typename T>
std::string FormatArray(const T* data, size_t len) {
    if (!data || len == 0) return "[]";
    std::ostringstream oss;
    oss << "[";
    for (size_t i = 0; i < len; ++i) {
        oss << data[i];
        if (i + 1 < len) oss << ", ";
    }
    oss << "]";
    return oss.str();
}

template <typename T>
struct DebugContext {
    const char* test_name;
    const char* operation;
    const T* lhs_data;
    size_t   lhs_len;
    const T* rhs_data;
    size_t   rhs_len;
    const T* args_data;
    size_t   args_len;
    T scalar;
    T expected_value;
    double tolerance;

    DebugContext() : test_name(""), operation(""), lhs_data(nullptr), lhs_len(0),
                     rhs_data(nullptr), rhs_len(0), args_data(nullptr), args_len(0),
                     scalar(T{}), expected_value(T{}), tolerance(0.0) {}
};

template <typename T>
std::string FormatDebugContext(const DebugContext<T>& ctx) {
    std::ostringstream msg;
    msg << "Test:        " << ctx.test_name << "\n";
    msg << "Operation:   " << (ctx.operation ? ctx.operation : "null") << "\n";
    if (ctx.lhs_data) msg << "LHS Coeffs:  " << FormatArray(ctx.lhs_data, ctx.lhs_len) << "\n";
    if (ctx.rhs_data) msg << "RHS Coeffs:  " << FormatArray(ctx.rhs_data, ctx.rhs_len) << "\n";
    if (ctx.args_data) msg << "Args:        " << FormatArray(ctx.args_data, ctx.args_len) << "\n";
    if (ctx.operation && ctx.operation[0] == '*' && !ctx.rhs_data) 
        msg << "Scalar:      " << ctx.scalar << "\n";
    msg << "Expected:    " << ctx.expected_value << "\n";
    if (ctx.tolerance > 0) msg << "Tolerance:   " << ctx.tolerance << "\n";
    return msg.str();
}

template <typename T>
::testing::AssertionResult AssertValueEq(DebugContext<T>& ctx, T actual, T expected) {
    bool match = false;
    if constexpr (std::is_floating_point_v<T>) {
        match = std::abs(actual - expected) <= ctx.tolerance;
    } else {
        match = actual == expected;
    }
    if (match) return ::testing::AssertionSuccess();

    std::ostringstream msg;
    msg << "[VALUE MISMATCH]\n";
    msg << FormatDebugContext(ctx);
    msg << "Actual:      " << actual << "\n";
    msg << "Hint:        Check Evaluate formula, argument indexing, or overflow\n";
    return ::testing::AssertionFailure() << msg.str();
}

template <typename T>
// Ищет пространство имён testing не в текущем контексте, а в корневой, глобальной области, и внутри него возьми тип AssertionResult
::testing::AssertionResult AssertCoefficientsEq(const DebugContext<T>& ctx,
                                                const Sequence<T>& actual_seq,
                                                T* expected_data, size_t expected_len) {
    if (actual_seq.GetLength() != expected_len) {
        std::ostringstream msg;
        msg << "[SIZE MISMATCH]\n";
        msg << FormatDebugContext(ctx);
        msg << "Expected Len: " << expected_len << "\n";
        msg << "Actual Len:   " << actual_seq.GetLength() << "\n";
        return ::testing::AssertionFailure() << msg.str();
    }
    
    for (size_t i = 0; i < expected_len; ++i) {
        T a = actual_seq.Get(i);
        T e = expected_data[i];
        bool eq = false;
        
        if constexpr (std::is_floating_point_v<T>) {
            eq = (std::abs(a - e) <= ctx.tolerance);
        } else {
            eq = (a == e);
        }
        
        if (!eq) {
            std::ostringstream msg;
            msg << "[COEFF MISMATCH at index " << i << "]\n";
            msg << FormatDebugContext(ctx);
            msg << "Expected Seq: " << FormatArray(expected_data, expected_len) << "\n";
            msg << "Actual Seq:   " << FormatSequence(actual_seq) << "\n";
            return ::testing::AssertionFailure() << msg.str();
        }
    }
    return ::testing::AssertionSuccess();
}


class LinearFormTest : public ::testing::Test {
protected:
    void SetUp() override {
        ::testing::FLAGS_gtest_stack_trace_depth = 10; // до 10 флагов стека ошибок базаем
    }
};

TEST_F(LinearFormTest, Constructor_Dimension) {
    double c_data[] = {5.0, -2.0, 0.0, 7.0};
    size_t c_len = 4;
    Sequence<double>* c_seq = new MutableArraySequence<double>(c_data, c_len);
    LinearForm<Sequence, double> form(c_seq);

    DebugContext<double> ctx;
    ctx.test_name = "Constructor_Dimension";
    ctx.operation = "constructor";
    ctx.lhs_data = c_data; 
    ctx.lhs_len = c_len;

    ASSERT_EQ(form.GetArity(), c_len - 1)
        << FormatDebugContext(ctx) << "Hint: Dimension must be GetLength() - 1.\n";
}

TEST_F(LinearFormTest, AddSubtract) {
    double c1[] = {1.0, 2.0, 3.0};
    double c2[] = {10.0, -5.0, 2.0};
    double exp_sum[] = {11.0, -3.0, 5.0};
    double exp_diff[] = {-9.0, 7.0, 1.0};
    
    Sequence<double>* s1 = new MutableListSequence<double>(c1, 3);
    Sequence<double>* s2 = new MutableListSequence<double>(c2, 3);
    LinearForm<Sequence, double> f1(s1), f2(s2);

    DebugContext<double> ctx;
    ctx.test_name = "AddSubtract";
    ctx.operation = "operator+";
    ctx.lhs_data = c1; ctx.lhs_len = 3;
    ctx.rhs_data = c2; ctx.rhs_len = 3;
    ctx.tolerance = 1e-9;

    auto res_sum = f1 + f2;
    ASSERT_TRUE(AssertCoefficientsEq(ctx, res_sum.GetCoefficients(), exp_sum, 3));

    ctx.operation = "operator-";
    auto res_diff = f1 - f2;
    ASSERT_TRUE(AssertCoefficientsEq(ctx, res_diff.GetCoefficients(), exp_diff, 3));
}

TEST_F(LinearFormTest, ScalarMultiply) {
    int c[] = {1, 2, 3};
    int exp[] = {3, 6, 9};
    Sequence<int>* s = new MutableArraySequence<int>(c, 3);
    LinearForm<Sequence, int> form(s);
    int scalar = 3;

    DebugContext<int> ctx;
    ctx.test_name = "ScalarMultiply";
    ctx.operation = "operator*";
    ctx.lhs_data = c; ctx.lhs_len = 3;
    ctx.scalar = scalar;
    ctx.tolerance = 0.0;

    auto res = form * scalar;
    ASSERT_TRUE(AssertCoefficientsEq(ctx, res.GetCoefficients(), exp, 3));
}

TEST_F(LinearFormTest, Evaluate) {
    double coeffs[] = {3.0, 4.0, -2.0};
    double args[] = {5.0, 1.0};
    double expected = 3.0 + 4.0 * args[0] - 2.0 * args[1];
    
    Sequence<double>* c_seq = new MutableArraySequence<double>(coeffs, 3);
    Sequence<double>* a_seq = new MutableListSequence<double>(args, 2);
    LinearForm<Sequence, double> form(c_seq);
    double actual = form.Evaluate(*a_seq);

    DebugContext<double> ctx;
    ctx.test_name = "Evaluate";
    ctx.operation = "Evaluate(args)";
    ctx.lhs_data = coeffs; ctx.lhs_len = 3;
    ctx.args_data = args; ctx.args_len = 2;
    ctx.expected_value = expected;
    ctx.tolerance = 1e-9;

    ASSERT_TRUE(AssertValueEq(ctx, actual, expected));
    delete a_seq;
}

TEST_F(LinearFormTest, Evaluate_MismatchDimensions_Throws) {
    double coeffs[] = {1.0, 2.0, 3.0};
    double short_args[] = {5.0};
    
    Sequence<double>* c_seq = new MutableArraySequence<double>(coeffs, 3);
    Sequence<double>* a_seq = new MutableListSequence<double>(short_args, 1);
    LinearForm<Sequence, double> form(c_seq);

    DebugContext<double> ctx;
    ctx.test_name = "Evaluate_Error";
    ctx.operation = "Evaluate(wrong_dim)";
    ctx.lhs_data = coeffs; ctx.lhs_len = 3;
    ctx.args_data = short_args; ctx.args_len = 1;

    SCOPED_TRACE(FormatDebugContext(ctx));
    try {
        form.Evaluate(*a_seq);
        FAIL() << FormatDebugContext(ctx) 
               << "Expected exception not thrown.\n";
    } catch (const InvalidArgumentException& e) {
        SUCCEED() << "Correctly caught: " << e.what();
    } catch (const std::exception& e) {
        FAIL() << "Wrong exception type. Caught: " << typeid(e).name() << "\n"
               << "Message: " << e.what() << "\n" << FormatDebugContext(ctx);
    }
    delete a_seq;
}


TEST_F(LinearFormTest, Complex_Arithmetic) {
    ComplexNumber c1[] = { {1.0, 2.0}, {3.0, 1.0}, {-1.0, 4.0} };
    ComplexNumber c2[] = { {0.0, 1.0}, {-1.0, 1.0}, {2.0, 2.0} };
    ComplexNumber exp_sum[] = { {1.0, 3.0}, {2.0, 1.0}, {1.0, 6.0} };
    ComplexNumber exp_diff[] = { {1.0, 1.0}, {4.0, 1.0}, {-3.0, 2.0} };
    
    Sequence<ComplexNumber>* s1 = new MutableArraySequence<ComplexNumber>(c1, 3);
    Sequence<ComplexNumber>* s2 = new MutableArraySequence<ComplexNumber>(c2, 3);
    LinearForm<Sequence, ComplexNumber> f1(s1), f2(s2);

    DebugContext<ComplexNumber> ctx;
    ctx.test_name = "Complex_Arithmetic";
    ctx.operation = "operator+";
    ctx.lhs_data = c1; ctx.lhs_len = 3;
    ctx.rhs_data = c2; ctx.rhs_len = 3;

    auto res_sum = f1 + f2;
    ASSERT_TRUE(AssertCoefficientsEq(ctx, res_sum.GetCoefficients(), exp_sum, 3));

    ctx.operation = "operator-";
    auto res_diff = f1 - f2;
    ASSERT_TRUE(AssertCoefficientsEq(ctx, res_diff.GetCoefficients(), exp_diff, 3));
}

TEST_F(LinearFormTest, Complex_Evaluate) {
    // F(x1, x2) = a0 + a1*x1 + a2*x2
    // a1*x1 = (3,1)*(2,0) = (6,2)
    // a2*x2 = (-1,4)*(1,1) = (-5,3)
    // Sum = (1,2)+(6,2)+(-5,3) = (2,7)
    
    ComplexNumber coeffs[] = { {1.0, 2.0}, {3.0, 1.0}, {-1.0, 4.0} };
    ComplexNumber args[]   = { {2.0, 0.0}, {1.0, 1.0} };
    ComplexNumber expected = {4.0, 7.0};

    Sequence<ComplexNumber>* c_seq = new MutableArraySequence<ComplexNumber>(coeffs, 3);
    Sequence<ComplexNumber>* a_seq = new MutableListSequence<ComplexNumber>(args, 2);
    LinearForm<Sequence, ComplexNumber> form(c_seq);
    ComplexNumber actual = form.Evaluate(*a_seq);

    DebugContext<ComplexNumber> ctx;
    ctx.test_name = "Complex_Evaluate";
    ctx.operation = "Evaluate(complex)";
    ctx.lhs_data = coeffs; ctx.lhs_len = 3;
    ctx.args_data = args; ctx.args_len = 2;
    ctx.expected_value = expected;

    ASSERT_TRUE(AssertValueEq(ctx, actual, expected));
    delete a_seq;
}