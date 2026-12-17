// Property tests, run for float, double and long double: each identity is
// checked on random inputs (fixed seed), plus known constants as anchors.
// No <cmath>: correctness is judged by the identities themselves
// (e.g. sqrt(x)^2 == x, exp(log x) == x). Tolerances scale with epsilon.
#include <algorithm>
#include <cassert>
#include <iostream>
#include <limits>
#include <random>

#include "basic/elementary/elementary.hpp"

namespace el = mfs::basic::elementary;

namespace {

std::mt19937 rng(20261217);

constexpr int kTrials = 1000;

template <typename T>
struct Check {
    using Limits = std::numeric_limits<T>;
    static constexpr T kInf = Limits::infinity();
    static constexpr T kTol = 1000 * Limits::epsilon();

    static T uniform(T lo, T hi) { return std::uniform_real_distribution<T>(lo, hi)(rng); }

    static int uniform_int(int lo, int hi) {
        return std::uniform_int_distribution<int>(lo, hi)(rng);
    }

    // Equal up to a relative tolerance (absolute near zero).
    static bool close(T a, T b) {
        return el::abs(a - b) <= kTol * std::max({T{1}, el::abs(a), el::abs(b)});
    }

    static bool is_nan(T x) { return x != x; }

    static void anchors() {
        assert(close(el::sqrt(T{2}), T{1.41421356237309504880L}));
        assert(close(el::exp(T{1}), T{2.71828182845904523536L}));
        assert(close(el::log(T{2}), T{0.69314718055994530942L}));
        assert(close(el::log(T{10}), T{2.30258509299404568402L}));
        assert(el::sqrt(T{0}) == 0);
        assert(el::sqrt(T{1}) == 1);
        assert(el::sqrt(T{144}) == 12);
        assert(el::exp(T{0}) == 1);
        assert(close(el::log(T{1}), 0));
        assert(el::pow(T{2}, 10) == 1024);
        assert(el::pow(T{2}, -2) == T{0.25});
        assert(el::pow(T{7}, 0) == 1);
        assert(el::abs(T{-3.5}) == T{3.5} && el::abs(T{3.5}) == T{3.5} && el::abs(T{0}) == 0);
    }

    static void abs_laws() {
        for (int t = 0; t < kTrials; ++t) {
            const T x = uniform(-1e6, 1e6);
            assert(el::abs(x) >= 0);
            assert(el::abs(-x) == el::abs(x));
        }
    }

    static void sqrt_laws() {
        for (int t = 0; t < kTrials; ++t) {
            const T x = uniform(0, 1e6), y = uniform(0, 1e6);
            const T r = el::sqrt(x);
            assert(r >= 0);
            assert(close(r * r, x));                          // inverse of squaring
            assert(close(el::sqrt(x * x), x));                // and the other way
            assert(close(el::sqrt(x * y), r * el::sqrt(y)));  // multiplicative
            if (x < y) assert(r <= el::sqrt(y));              // monotone
        }
        // Wide dynamic range, scaled to what T can hold.
        const T big = el::pow(T{10}, Limits::max_exponent10 / 2);
        for (T x : {1 / big, 1 / big / 1000, T{1}, big, big * 1000}) {
            assert(close(el::sqrt(x) * el::sqrt(x) / x, 1));
        }
    }

    static void exp_log_laws() {
        for (int t = 0; t < kTrials; ++t) {
            const T a = uniform(-10, 10), b = uniform(-10, 10);
            const T x = uniform(1e-6, 1e6), y = uniform(1e-6, 1e6);
            assert(close(el::exp(a + b), el::exp(a) * el::exp(b)));  // exp: + becomes *
            assert(close(el::log(x * y), el::log(x) + el::log(y)));  // log: * becomes +
            assert(close(el::exp(el::log(x)), x));                   // inverses
            assert(close(el::log(el::exp(a)), a));
            assert(close(el::exp(-a) * el::exp(a), 1));
            assert(close(el::log(1 / x), -el::log(x)));
        }
        const T big = el::pow(T{10}, Limits::max_exponent10 / 2);
        for (T x : {1 / big, big}) assert(close(el::exp(el::log(x)) / x, 1));
    }

    static void pow_laws() {
        for (int t = 0; t < kTrials; ++t) {
            const T x = uniform(0.5, 2);
            const int m = uniform_int(-6, 6), n = uniform_int(-6, 6);
            assert(close(el::pow(x, m + n), el::pow(x, m) * el::pow(x, n)));
            assert(close(el::pow(x, m * n), el::pow(el::pow(x, m), n)));
            assert(close(el::pow(x, m) * el::pow(x, -m), 1));
            assert(close(el::pow(x, 5), el::exp(5 * el::log(x))));  // x^n = e^(n ln x)
        }
    }

    static void edge_cases() {
        assert(is_nan(el::sqrt(T{-1})));
        assert(is_nan(el::log(T{-1})));
        assert(el::log(T{0}) == -kInf);
        assert(el::sqrt(kInf) == kInf);
        assert(el::log(kInf) == kInf);
        assert(el::exp(T{100000}) == kInf);
        assert(el::exp(T{-100000}) == 0);
        assert(is_nan(el::sqrt(Limits::quiet_NaN())));
        assert(is_nan(el::exp(Limits::quiet_NaN())));
        assert(el::pow(T{0}, 0) == 1);
        assert(el::pow(T{0}, -1) == kInf);
    }

    static void run() {
        anchors();
        abs_laws();
        sqrt_laws();
        exp_log_laws();
        pow_laws();
        edge_cases();
    }
};

}  // namespace

int main() {
    Check<float>::run();
    Check<double>::run();
    Check<long double>::run();
    std::cout << "elementary: all tests passed\n";
    return 0;
}
