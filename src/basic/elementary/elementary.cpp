#include "basic/elementary/elementary.hpp"

#include <limits>
#include <type_traits>

namespace mfs::basic::elementary {

namespace {

template <typename T>
constexpr bool is_nan(T x) { return x != x; }

/** ln 2, to more digits than any supported T holds. */
template <typename T>
constexpr T ln2() { return static_cast<T>(0.693147180559945309417232121458176568L); }

}  // namespace

template <typename T>
T abs(T x) { return x < T{0} ? -x : x; }

template <typename T>
T sqrt(T a) {
    static_assert(std::is_floating_point_v<T>, "sqrt needs a floating-point type");
    if (is_nan(a) || a < T{0}) return std::numeric_limits<T>::quiet_NaN();
    if (a == T{0} || a == std::numeric_limits<T>::infinity()) return a;

    T guess = a > T{1} ? a : T{1};
    for (;;) {
        const T next = (guess + a / guess) / T{2};
        if (next >= guess) return guess;  // no longer decreasing: converged
        guess = next;
    }
}

template <typename T>
T pow(T base, int n) {
    // long long so that n == INT_MIN can be negated safely.
    long long e = n;
    const bool negative = e < 0;
    if (negative) e = -e;
    T result{1};
    for (; e > 0; e >>= 1) {
        if (e & 1) result *= base;
        base *= base;
    }
    return negative ? T{1} / result : result;
}

template <typename T>
T exp(T x) {
    static_assert(std::is_floating_point_v<T>, "exp needs a floating-point type");
    using Limits = std::numeric_limits<T>;
    if (is_nan(x)) return x;
    // Beyond these e^x overflows to infinity / underflows to zero.
    if (x > static_cast<T>(Limits::max_exponent) * ln2<T>()) return Limits::infinity();
    if (x < static_cast<T>(Limits::min_exponent - Limits::digits) * ln2<T>()) return T{0};

    int halvings = 0;
    for (; abs(x) > T{1} / T{2}; x /= T{2}) ++halvings;

    T term{1}, sum{1};
    for (int k = 1; abs(term) > Limits::epsilon() * sum; ++k) {
        term *= x / static_cast<T>(k);
        sum += term;
    }
    for (int i = 0; i < halvings; ++i) sum *= sum;
    return sum;
}

template <typename T>
T log(T x) {
    static_assert(std::is_floating_point_v<T>, "log needs a floating-point type");
    using Limits = std::numeric_limits<T>;
    if (is_nan(x) || x < T{0}) return Limits::quiet_NaN();
    if (x == T{0}) return -Limits::infinity();
    if (x == Limits::infinity()) return x;

    int k = 0;
    for (; x >= T{2}; x /= T{2}) ++k;
    for (; x < T{1}; x *= T{2}) --k;

    const T s = (x - T{1}) / (x + T{1});  // 0 <= s <= 1/3
    const T s2 = s * s;
    T power = s, sum{0};
    for (int j = 1;; j += 2) {
        const T term = power / static_cast<T>(j);
        sum += term;
        power *= s2;
        if (term <= Limits::epsilon() * sum) break;
    }
    return static_cast<T>(k) * ln2<T>() + T{2} * sum;
}

// Explicit instantiations: add a floating-point type here to support it.
#define MFS_INSTANTIATE_ELEMENTARY(T) \
    template T abs<T>(T);             \
    template T sqrt<T>(T);            \
    template T pow<T>(T, int);        \
    template T exp<T>(T);             \
    template T log<T>(T);

MFS_INSTANTIATE_ELEMENTARY(float)
MFS_INSTANTIATE_ELEMENTARY(double)
MFS_INSTANTIATE_ELEMENTARY(long double)

#undef MFS_INSTANTIATE_ELEMENTARY

}  // namespace mfs::basic::elementary
