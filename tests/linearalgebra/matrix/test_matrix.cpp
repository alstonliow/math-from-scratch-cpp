// Property tests: each algebraic law is checked on random integer matrices
// (exact arithmetic, fixed seed), plus one hand-computed anchor.
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
#include <stdexcept>
#include <vector>

#include "linearalgebra/matrix/matrix.hpp"

using mfs::linearalgebra::matrix::Matrix;
using M = Matrix<long long>;

namespace {

std::mt19937 rng(20261217);

std::size_t dim() { return std::uniform_int_distribution<std::size_t>(1, 6)(rng); }

M random_matrix(std::size_t rows, std::size_t cols) {
    std::uniform_int_distribution<long long> entry(-9, 9);
    M a(rows, cols);
    for (std::size_t i = 0; i < rows; ++i)
        for (std::size_t j = 0; j < cols; ++j) a(i, j) = entry(rng);
    return a;
}

// I with its rows shuffled.
M random_permutation(std::size_t n) {
    std::vector<std::size_t> order(n);
    std::iota(order.begin(), order.end(), 0);
    std::shuffle(order.begin(), order.end(), rng);
    M p(n, n);
    for (std::size_t i = 0; i < n; ++i) p(i, order[i]) = 1;
    return p;
}

template <typename F>
bool throws_invalid_argument(F&& f) {
    try {
        f();
    } catch (const std::invalid_argument&) {
        return true;
    }
    return false;
}

void anchor() {
    const M a{{1, 2}, {3, 4}}, b{{5, 6}, {7, 8}};
    assert((a * b == M{{19, 22}, {43, 50}}));
}

void multiplication_laws() {
    const auto m = dim(), n = dim(), p = dim(), q = dim();
    const M a = random_matrix(m, n), b = random_matrix(n, p), c = random_matrix(p, q);
    const M b2 = random_matrix(n, p);

    assert((a * b) * c == a * (b * c));          // associativity
    assert(a * (b + b2) == a * b + a * b2);      // distributivity
    assert(a * M::identity(n) == a);             // right identity
    assert(M::identity(m) * a == a);             // left identity
    assert((a * 3) * b == (a * b) * 3);          // scalars pass through
}

void transpose_laws() {
    const auto m = dim(), n = dim(), p = dim();
    const M a = random_matrix(m, n), b = random_matrix(n, p);

    assert(a.transpose().transpose() == a);
    assert((a * b).transpose() == b.transpose() * a.transpose());  // order reverses
    assert((a.transpose() * a).is_symmetric());
    assert((a * a.transpose()).is_symmetric());
}

void permutation_laws() {
    const auto n = dim();
    const M p = random_permutation(n);
    assert(p.is_permutation());
    assert(p.transpose() * p == M::identity(n));  // P^-1 = P^T
    assert((p * random_permutation(n)).is_permutation());
    assert(!(M::identity(n) * 2).is_permutation());
}

void shape_errors() {
    assert(throws_invalid_argument([] { (void)(M(2, 3) * M(2, 3)); }));
    assert(throws_invalid_argument([] { (void)(M(2, 3) + M(3, 2)); }));
    assert(throws_invalid_argument([] { (void)M{{1, 2}, {3}}; }));
}

}  // namespace

int main() {
    anchor();
    for (int round = 0; round < 200; ++round) {
        multiplication_laws();
        transpose_laws();
        permutation_laws();
    }
    shape_errors();
    std::cout << "matrix: all property tests passed\n";
    return 0;
}
