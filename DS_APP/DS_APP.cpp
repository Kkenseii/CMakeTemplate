// Copyright 2026 Fomin Egor

#include <exception>
#include <iostream>
#include <string>
#include <vector>

#include "../lib_math_calc/calculator.h"

int main() {
    Expression expression;
    std::string choice;

    while (true) {
        // current expression and variables
        std::cout << "Current expression:\n";
        if (!expression.is_set()) {
            std::cout << "(not set)\n\n";
        } else {
            std::cout << expression.text() << "\n\n";
            std::cout << "Variables and values:\n";
            std::vector<std::string> names = expression.variable_names();
            for (size_t i = 0; i < names.size(); i++) {
                if (i > 0) {
                    std::cout << ", ";
                }
                std::cout << names[i] << " = ";
                if (expression.has_value(names[i])) {
                    std::cout << expression.get_value(names[i]);
                } else {
                    std::cout << "?";
                }
            }
            std::cout << "\n\n";
        }

        std::cout << "Menu:\n";
        std::cout << "1. Create a new expression\n";
        std::cout << "2. Set variables\n";
        std::cout << "3. Calculate the expression\n";
        std::cout << "0. Exit\n\n";
        std::cout << "Your choice: ";
        if (!std::getline(std::cin, choice)) {
            break;
        }

        if (choice == "1") {
            std::cout << "Enter the expression: ";
            std::string text;
            if (!std::getline(std::cin, text)) {
                break;
            }
            try {
                expression.set_expression(text);
            }
            catch (const std::exception& error) {
                std::cout << error.what() << "\n";
            }
        } else if (choice == "2") {
            if (!expression.is_set()) {
                std::cout << "Create an expression first.\n";
            } else {
                std::vector<std::string> names = expression.variable_names();
                for (size_t i = 0; i < names.size(); i++) {
                    bool done = false;
                    while (!done) {
                        std::cout << names[i] << " = ";
                        std::string line;
                        if (!std::getline(std::cin, line)) {
                            return 0;
                        }
                        try {
                            expression.set_variable(names[i], std::stod(line));
                            done = true;
                        }
                        catch (const std::exception&) {
                            std::cout << "Enter a real number.\n";
                        }
                    }
                }
            }
        } else if (choice == "3") {
            try {
                std::cout << "Result: " << expression.calculate() << "\n";
            }
            catch (const std::exception& error) {
                std::cout << "Error: " << error.what() << "\n";
            }
        } else if (choice == "0") {
            break;
        } else {
            std::cout << "Unknown menu item.\n";
        }
        std::cout << "\n";
    }
    return 0;
}
