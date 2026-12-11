// Copyright 2026 Fomin Egor

#include "../Algorithms/Algorithms.h"

#include <stdexcept>
#include <string>

float division(int a, int b) {
    if (b == 0) {
        throw std::invalid_argument("Input Error: can't divide by zero!");
    }
    return static_cast<float>(a) / b;
}

bool check_breckets(std::string expression) {
    StackOnMass<char> stack(expression.size());

    for (size_t i = 0; i < expression.size(); i++) {
        char c = expression[i];
        if (c == '(' || c == '[' || c == '{') {
            stack.push(c);
        }
        else if (c == ')' || c == ']' || c == '}') {
            if (stack.is_empty()) {
                return false;
            }
            if ((c == ')' && stack.top() == '(') ||
                (c == '}' && stack.top() == '{') ||
                (c == ']' && stack.top() == '[')) {
                stack.pop();
            }
            else {
                return false;
            }
        }
    }

    return stack.is_empty();
}