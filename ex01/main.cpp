#include "RPN.hpp"

#include <iostream>
#include <stdexcept>

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Error" << std::endl;
        return 1;
    }

    try {
        const long result = RPN::evaluate(argv[1]);
        std::cout << result << std::endl;
    } catch (const std::exception&) {
        std::cerr << "Error" << std::endl;
        return 1;
    }

    return 0;
}
