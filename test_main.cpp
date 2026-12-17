#include "validator.h"
#include <cassert>
#include <iostream>

int main() {
    assert(isPasswordValid("abc1") == false);
    assert(isPasswordValid("abcdef") == false);
    assert(isPasswordValid("abc123") == true);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}