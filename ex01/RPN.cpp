#include "RPN.hpp"

#include <cstdlib>
#include <limits>
#include <sstream>
#include <stdexcept>

bool RPN::isOperator(const std::string& token) {
    return token.size() == 1 &&
           (token[0] == '+' || token[0] == '-' || token[0] == '*' || token[0] == '/');
}

long RPN::applyOperator(long left, long right, char op) {
    if (op == '+') {
        return left + right;
    }
    if (op == '-') {
        return left - right;
    }
    if (op == '*') {
        return left * right;
    }
    if (op == '/') {
        if (right == 0) {
            throw std::runtime_error("division by zero");
        }
        return left / right;
    }
    throw std::runtime_error("invalid operator");
}

long RPN::evaluate(const std::string& expression) {
    std::istringstream input(expression);
    std::list<long> stack;
    std::string token;

    while (input >> token) {
        if (isOperator(token)) {
            if (stack.size() < 2) {
                throw std::runtime_error("not enough operands");
            }

            const long right = stack.back();
            stack.pop_back();
            const long left = stack.back();
            stack.pop_back();

            stack.push_back(applyOperator(left, right, token[0]));
            continue;
        }

        if (token.size() != 1 || token[0] < '0' || token[0] > '9') {
            throw std::runtime_error("invalid token");
        }

        stack.push_back(static_cast<long>(token[0] - '0'));
    }

    if (stack.size() != 1) {
        throw std::runtime_error("invalid expression");
    }

    return stack.back();
}
