#include <cassert>
#include <iostream>

#include "probability/probability.hpp"

int main() {
    using mfs::probability::choose;
    assert(choose(5, 0) == 1);
    assert(choose(5, 2) == 10);
    assert(choose(10, 3) == 120);
    assert(choose(3, 5) == 0);
    std::cout << "probability: all tests passed\n";
    return 0;
}
