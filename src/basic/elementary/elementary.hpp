#ifndef MFS_BASIC_ELEMENTARY_ELEMENTARY_HPP
#define MFS_BASIC_ELEMENTARY_ELEMENTARY_HPP

/**
 * Elementary functions written from scratch (no <cmath>).
 *
 * Templates over a floating-point type @p T. The definitions are in
 * elementary.cpp, which explicitly instantiates them for `float`, `double`
 * and `long double`. Every tolerance and limit comes from
 * `std::numeric_limits<T>`, so accuracy scales with the precision of @p T.
 */
namespace mfs::basic::elementary {

/** @brief Absolute value |x|. */
template <typename T>
T abs(T x);

/**
 * @brief Square root, by Newton's method x <- (x + a/x) / 2.
 *
 * Starting from max(a, 1), which is never below sqrt(a), the iterates
 * decrease monotonically to sqrt(a). Returns NaN for a < 0.
 */
template <typename T>
T sqrt(T a);

/**
 * @brief base^n for an integer exponent, by repeated squaring (O(log n)).
 *
 * A negative @p n gives 1 / base^|n|.
 */
template <typename T>
T pow(T base, int n);

/**
 * @brief e^x. Halves x until |x| <= 1/2, sums the Taylor series
 *        1 + x + x^2/2! + ..., then squares the result back up.
 */
template <typename T>
T exp(T x);

/**
 * @brief Natural logarithm ln x. Writes x = m * 2^k with m in [1, 2), so
 *        ln x = k ln 2 + ln m, and sums ln m = 2 (s + s^3/3 + s^5/5 + ...)
 *        with s = (m - 1) / (m + 1).
 *
 * Returns -infinity for x == 0 and NaN for x < 0.
 */
template <typename T>
T log(T x);

}  // namespace mfs::basic::elementary

#endif  // MFS_BASIC_ELEMENTARY_ELEMENTARY_HPP
