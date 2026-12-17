#include "validator.h"
#include <cctype>

bool isPasswordValid(const std::string& password) {
    if (password.size() < 6) {
        return false;
    }

    bool hasDigit = false;
    for (unsigned char ch : password) {
        if (std::isdigit(ch)) {
            hasDigit = true;
            break;
        }
    }

    return hasDigit;
}