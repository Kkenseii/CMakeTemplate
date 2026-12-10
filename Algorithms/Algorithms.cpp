// Copyright 2026 Fomin Egor

#include <stdexcept>
#include "../Algorithms/Algorithms.h"

float division(int a, int b) {
    if (b == 0) {
        throw std::invalid_argument("Input Error: can't divide by zero!");
    }
    return static_cast<float>(a) / b;
}


bool check_breckets(std::string expression) {
    StackOnMass<char> stack(expression.size());

    for (int i = 0; i < expression.size(); i++) {
        if (expression[i] == '(' ||
            expression[i] == '[' || 
            expression[i] == '{' ) {
            stack.push(expression[i]);
        } 
        else if (expression[i] == ')' ||
            expression[i] == ']' ||
            expression[i] == '}'){
            if (stack.is_empty()) {
                return false;
            }
            if ((expression[i] == ')' && stack.top() == '(') ||
                (expression[i] == '}' && stack.top() == '{') ||
                (expression[i] == ']' && stack.top() == '[')) {

                char tmp = stack.pop();
            }
            else if ((expression[i] == ')' && stack.top() == '(') ||
                (expression[i] == '}' && stack.top() == '{') ||
                (expression[i] == ']' && stack.top() == '[')) return false;
        }
    }

    return stack.is_empty();
}