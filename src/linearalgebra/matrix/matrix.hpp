#ifndef MFS_LINEARALGEBRA_MATRIX_MATRIX_HPP
#define MFS_LINEARALGEBRA_MATRIX_MATRIX_HPP

#include <cstddef>
#include <initializer_list>
#include <vector>

namespace mfs::linearalgebra::matrix {

/**
 * @brief A dense m-by-n matrix over the scalar type @p T, stored row-major.
 *
 * The definitions are in matrix.cpp, which explicitly instantiates the class
 * for the built-in arithmetic types (`int`, `long long`, `float`, `double`,
 * `long double`). To use another scalar type, add it to the list at the
 * bottom of matrix.cpp.
 *
 * @tparam T Scalar type. Needs `+`, `-`, `*`, `==`, and `T{0}` / `T{1}` as
 *           the additive and multiplicative identities.
 */
template <typename T>
class Matrix {
public:
    using value_type = T;

    /** @brief Constructs the empty 0-by-0 matrix. */
    Matrix() = default;

    /** @brief Constructs a @p rows-by-@p cols matrix with every entry `T{}` (zero). */
    Matrix(std::size_t rows, std::size_t cols);

    /**
     * @brief Constructs a matrix from nested braces, one inner list per row.
     *
     * @code
     * Matrix<long long> a{{1, 2}, {3, 4}};
     * @endcode
     *
     * @throws std::invalid_argument if the rows differ in length.
     */
    Matrix(std::initializer_list<std::initializer_list<T>> rows);

    /** @brief Returns the @p n-by-@p n identity matrix I. */
    static Matrix identity(std::size_t n);

    /** @brief Number of rows. */
    std::size_t rows() const;

    /** @brief Number of columns. */
    std::size_t cols() const;

    /** @brief True if the matrix has as many rows as columns. */
    bool is_square() const;

    /**
     * @brief Entry (@p i, @p j), counted from zero.
     * @pre `i < rows()` and `j < cols()` (checked by `assert`).
     */
    T& operator()(std::size_t i, std::size_t j);

    /** @copydoc operator()(std::size_t,std::size_t) */
    const T& operator()(std::size_t i, std::size_t j) const;

    /**
     * @brief Entrywise sum, in place.
     * @throws std::invalid_argument if the shapes differ.
     */
    Matrix& operator+=(const Matrix& other);

    /**
     * @brief Entrywise difference, in place.
     * @throws std::invalid_argument if the shapes differ.
     */
    Matrix& operator-=(const Matrix& other);

    /** @brief Multiplies every entry by @p scalar, in place. */
    Matrix& operator*=(const T& scalar);

    /** @brief Returns the transpose Aᵀ, with `(Aᵀ)(j, i) == A(i, j)`. */
    Matrix transpose() const;

    /** @brief True if the matrix is square and equals its transpose, Sᵀ = S. */
    bool is_symmetric() const;

    /**
     * @brief True if the matrix is a permutation matrix.
     *
     * That is, I with its rows reordered: exactly one 1 in each row and each
     * column, and 0 everywhere else.
     */
    bool is_permutation() const;

    /** @brief Equal when the shapes match and every entry is equal. */
    friend bool operator==(const Matrix& a, const Matrix& b) {
        return a.rows_ == b.rows_ && a.cols_ == b.cols_ && a.data_ == b.data_;
    }

    /** @brief Negation of `operator==`. */
    friend bool operator!=(const Matrix& a, const Matrix& b) { return !(a == b); }

private:
    void require_same_shape(const Matrix& other) const;

    std::size_t rows_ = 0;
    std::size_t cols_ = 0;
    std::vector<T> data_;
};

/** @brief Entrywise sum A + B. @throws std::invalid_argument if the shapes differ. */
template <typename T>
Matrix<T> operator+(Matrix<T> a, const Matrix<T>& b);

/** @brief Entrywise difference A − B. @throws std::invalid_argument if the shapes differ. */
template <typename T>
Matrix<T> operator-(Matrix<T> a, const Matrix<T>& b);

/** @brief Scalar multiple A·s. */
template <typename T>
Matrix<T> operator*(Matrix<T> a, const typename Matrix<T>::value_type& s);

/** @brief Scalar multiple s·A. */
template <typename T>
Matrix<T> operator*(const typename Matrix<T>::value_type& s, Matrix<T> a);

/**
 * @brief Matrix product AB, where `(AB)_ij = Σ_k a_ik · b_kj`.
 *
 * The loops run in i-k-j order so that both operands and the result are
 * walked row by row, which is cache-friendly for row-major storage.
 *
 * @throws std::invalid_argument unless `a.cols() == b.rows()`.
 */
template <typename T>
Matrix<T> operator*(const Matrix<T>& a, const Matrix<T>& b);

}  // namespace mfs::linearalgebra::matrix

#endif  // MFS_LINEARALGEBRA_MATRIX_MATRIX_HPP
