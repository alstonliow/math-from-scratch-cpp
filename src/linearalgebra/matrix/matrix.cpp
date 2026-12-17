#include "matrix.hpp"

#include <cassert>
#include <stdexcept>

namespace mfs::linearalgebra::matrix {

template <typename T>
Matrix<T>::Matrix(std::size_t rows, std::size_t cols)
    : rows_(rows), cols_(cols), data_(rows * cols) {}

template <typename T>
Matrix<T>::Matrix(std::initializer_list<std::initializer_list<T>> rows)
    : rows_(rows.size()), cols_(rows.size() ? rows.begin()->size() : 0) {
    data_.reserve(rows_ * cols_);
    for (const auto& row : rows) {
        if (row.size() != cols_) {
            throw std::invalid_argument("Matrix: rows have different lengths");
        }
        data_.insert(data_.end(), row.begin(), row.end());
    }
}

template <typename T>
Matrix<T> Matrix<T>::identity(std::size_t n) {
    Matrix I(n, n);
    for (std::size_t i = 0; i < n; ++i) I(i, i) = T{1};
    return I;
}

template <typename T>
std::size_t Matrix<T>::rows() const { return rows_; }

template <typename T>
std::size_t Matrix<T>::cols() const { return cols_; }

template <typename T>
bool Matrix<T>::is_square() const { return rows_ == cols_; }

template <typename T>
T& Matrix<T>::operator()(std::size_t i, std::size_t j) {
    assert(i < rows_ && j < cols_);
    return data_[i * cols_ + j];
}

template <typename T>
const T& Matrix<T>::operator()(std::size_t i, std::size_t j) const {
    assert(i < rows_ && j < cols_);
    return data_[i * cols_ + j];
}

template <typename T>
Matrix<T>& Matrix<T>::operator+=(const Matrix& other) {
    require_same_shape(other);
    for (std::size_t k = 0; k < data_.size(); ++k) data_[k] += other.data_[k];
    return *this;
}

template <typename T>
Matrix<T>& Matrix<T>::operator-=(const Matrix& other) {
    require_same_shape(other);
    for (std::size_t k = 0; k < data_.size(); ++k) data_[k] -= other.data_[k];
    return *this;
}

template <typename T>
Matrix<T>& Matrix<T>::operator*=(const T& scalar) {
    for (auto& x : data_) x *= scalar;
    return *this;
}

template <typename T>
Matrix<T> Matrix<T>::transpose() const {
    Matrix t(cols_, rows_);
    for (std::size_t i = 0; i < rows_; ++i)
        for (std::size_t j = 0; j < cols_; ++j) t(j, i) = (*this)(i, j);
    return t;
}

template <typename T>
bool Matrix<T>::is_symmetric() const {
    return is_square() && *this == transpose();
}

template <typename T>
bool Matrix<T>::is_permutation() const {
    if (!is_square()) return false;
    std::vector<bool> column_used(cols_, false);
    for (std::size_t i = 0; i < rows_; ++i) {
        std::size_t ones = 0;
        for (std::size_t j = 0; j < cols_; ++j) {
            const T& x = (*this)(i, j);
            if (x == T{1}) {
                if (column_used[j]) return false;
                column_used[j] = true;
                ++ones;
            } else if (x != T{0}) {
                return false;
            }
        }
        if (ones != 1) return false;
    }
    return true;
}

template <typename T>
void Matrix<T>::require_same_shape(const Matrix& other) const {
    if (rows_ != other.rows_ || cols_ != other.cols_) {
        throw std::invalid_argument("Matrix: shape mismatch");
    }
}

template <typename T>
Matrix<T> operator+(Matrix<T> a, const Matrix<T>& b) { return a += b; }

template <typename T>
Matrix<T> operator-(Matrix<T> a, const Matrix<T>& b) { return a -= b; }

template <typename T>
Matrix<T> operator*(Matrix<T> a, const typename Matrix<T>::value_type& s) {
    return a *= s;
}

template <typename T>
Matrix<T> operator*(const typename Matrix<T>::value_type& s, Matrix<T> a) {
    return a *= s;
}

template <typename T>
Matrix<T> operator*(const Matrix<T>& a, const Matrix<T>& b) {
    if (a.cols() != b.rows()) {
        throw std::invalid_argument("Matrix: inner dimensions do not match");
    }
    Matrix<T> product(a.rows(), b.cols());
    for (std::size_t i = 0; i < a.rows(); ++i)
        for (std::size_t k = 0; k < a.cols(); ++k)
            for (std::size_t j = 0; j < b.cols(); ++j)
                product(i, j) += a(i, k) * b(k, j);
    return product;
}

// Explicit instantiations: add a scalar type here to support it.
#define MFS_INSTANTIATE_MATRIX(T)                                  \
    template class Matrix<T>;                                      \
    template Matrix<T> operator+(Matrix<T>, const Matrix<T>&);     \
    template Matrix<T> operator-(Matrix<T>, const Matrix<T>&);     \
    template Matrix<T> operator*(Matrix<T>, const T&);             \
    template Matrix<T> operator*(const T&, Matrix<T>);             \
    template Matrix<T> operator*(const Matrix<T>&, const Matrix<T>&);

MFS_INSTANTIATE_MATRIX(int)
MFS_INSTANTIATE_MATRIX(long long)
MFS_INSTANTIATE_MATRIX(float)
MFS_INSTANTIATE_MATRIX(double)
MFS_INSTANTIATE_MATRIX(long double)

#undef MFS_INSTANTIATE_MATRIX

}  // namespace mfs::linearalgebra::matrix
