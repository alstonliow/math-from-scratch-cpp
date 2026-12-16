#pragma once

#include <cstdint>

namespace mfs::probability {

// Binomial coefficient C(n, k). Returns 0 if k > n.
std::uint64_t choose(std::uint64_t n, std::uint64_t k);

}  // namespace mfs::probability
