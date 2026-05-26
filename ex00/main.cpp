#include "BitcoinExchange.hpp"

#include <iostream>

static string BuildDataPathFromInput(const string& inputPath) {
    const string::size_type slashPos = inputPath.find_last_of('/');
    if (slashPos == string::npos) {
        return "data.csv";
    }
    return inputPath.substr(0, slashPos + 1) + "data.csv";
}

int main(int argc, char** argv) {
    if (argc != 2) {
        WriteLine("Error: could not open file.");
        return 1;
    }

    const string inputPath = argv[1];
    BitcoinExchange exchange;
    if (!exchange.loadDatabase("data.csv")) {
        const string fallbackDataPath = BuildDataPathFromInput(inputPath);
        if (!exchange.loadDatabase(fallbackDataPath)) {
            WriteLine("Error: could not open file.");
            return 1;
        }
    }

    exchange.processInputFile(inputPath);
    return 0;
}