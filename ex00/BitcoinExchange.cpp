#include "BitcoinExchange.hpp"

#include <cerrno>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <regex>
#include <sstream>

void WriteLine(const string& message) {
    std::cout << message << std::endl;
}

BitcoinExchange::BitcoinExchange() {}

BitcoinExchange::BitcoinExchange(const BitcoinExchange& other) : _rates(other._rates) {}

BitcoinExchange& BitcoinExchange::operator=(const BitcoinExchange& other) {
    if (this != &other) {
        _rates = other._rates;
    }
    return *this;
}

BitcoinExchange::~BitcoinExchange() {}

string BitcoinExchange::trim(const string& value) {
    string::size_type begin = 0;
    string::size_type end = value.size();

    while (begin < end && (value[begin] == ' ' || value[begin] == '\t')) {
        ++begin;
    }
    while (end > begin && (value[end - 1] == ' ' || value[end - 1] == '\t')) {
        --end;
    }
    return value.substr(begin, end - begin);
}

static bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

bool BitcoinExchange::isValidDate(const string& date) {
    static const std::regex datePattern("^[0-9]{4}-[0-9]{2}-[0-9]{2}$");
    if (!std::regex_match(date, datePattern)) {
        return false;
    }

    const int year = std::atoi(date.substr(0, 4).c_str());
    const int month = std::atoi(date.substr(5, 2).c_str());
    const int day = std::atoi(date.substr(8, 2).c_str());

    if (month < 1 || month > 12) {
        return false;
    }

    int daysInMonth[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if (isLeapYear(year)) {
        daysInMonth[1] = 29;
    }
    if (day < 1 || day > daysInMonth[month - 1]) {
        return false;
    }

    return true;
}

bool BitcoinExchange::toDouble(const string& value, double& result) {
    if (value.empty()) {
        return false;
    }

    std::size_t parsedChars = 0;
    try {
        result = std::stod(value, &parsedChars);
    } catch (const std::exception&) {
        return false;
    }

    return parsedChars == value.size();
}

bool BitcoinExchange::parseCsvLine(const string& line, string& date, double& rate) {
    static const std::regex csvPattern(
        "^[[:space:]]*([0-9]{4}-[0-9]{2}-[0-9]{2})[[:space:]]*[|,][[:space:]]*([-+]?(?:[0-9]+(?:\\.[0-9]*)?|\\.[0-9]+))[[:space:]]*$"
    );

    std::smatch match;
    if (!std::regex_match(line, match, csvPattern)) {
        return false;
    }

    date = match[1].str();
    const string rateValue = match[2].str();

    if (!isValidDate(date) || !toDouble(rateValue, rate)) {
        return false;
    }
    return true;
}

bool BitcoinExchange::parseInputLine(const string& line, string& date, string& value) {
    string::size_type sepPos = line.find('|');
    if (sepPos == string::npos) {
        sepPos = line.find(',');
    }
    if (sepPos == string::npos) {
        return false;
    }

    date = trim(line.substr(0, sepPos));
    value = trim(line.substr(sepPos + 1));
    if (date.empty() || value.empty()) {
        return false;
    }

    return true;
}

bool BitcoinExchange::loadDatabase(const string& databasePath) {
    FileStream file(databasePath.c_str());
    if (!file.is_open()) {
        return false;
    }

    _rates.clear();

    string line;
    bool firstLine = true;
    while (std::getline(file, line)) {
        if (line.empty()) {
            continue;
        }

        if (firstLine) {
            firstLine = false;
            const string header = trim(line);
            if (header == "date,exchange_rate" || header == "date|exchange_rate") {
                continue;
            }
        }

        string date;
        double rate = 0.0;
        if (!parseCsvLine(line, date, rate)) {
            continue;
        }

        if (_rates.empty() || _rates.back().first < date) {
            _rates.push_back(std::make_pair(date, rate));
            continue;
        }

        std::deque< std::pair<string, double> >::iterator it = _rates.begin();
        while (it != _rates.end() && it->first < date) {
            ++it;
        }
        if (it != _rates.end() && it->first == date) {
            it->second = rate;
        } else {
            _rates.insert(it, std::make_pair(date, rate));
        }
    }

    return !_rates.empty();
}

double BitcoinExchange::findRateForDate(const string& date) const {
    if (_rates.empty() || date < _rates.front().first) {
        return -1.0;
    }

    std::size_t left = 0;
    std::size_t right = _rates.size();

    while (left < right) {
        const std::size_t mid = left + (right - left) / 2;
        if (_rates[mid].first <= date) {
            left = mid + 1;
        } else {
            right = mid;
        }
    }

    return _rates[left - 1].second;
}

void BitcoinExchange::processInputFile(const string& inputPath) const {
    FileStream file(inputPath.c_str());
    if (!file.is_open()) {
        WriteLine("Error: could not open file.");
        return;
    }

    string line;
    bool firstLine = true;
    while (std::getline(file, line)) {
        if (line.empty()) {
            continue;
        }

        if (firstLine) {
            firstLine = false;
            const string header = trim(line);
            if (header == "date | value" || header == "date,exchange_rate") {
                continue;
            }
        }

        string date;
        string valueToken;
        if (!parseInputLine(line, date, valueToken) || !isValidDate(date)) {
            std::cout << "Error: bad input => " << line << std::endl;
            continue;
        }

        double value = 0.0;
        if (!toDouble(valueToken, value)) {
            std::cout << "Error: bad input => " << line << std::endl;
            continue;
        }
        if (value < 0.0) {
            WriteLine("Error: not a positive number.");
            continue;
        }
        if (value > 1000.0) {
            WriteLine("Error: too large a number.");
            continue;
        }

        const double rate = findRateForDate(date);
        if (rate < 0.0) {
            std::cout << "Error: bad input => " << line << std::endl;
            continue;
        }

        std::cout << date << " => " << valueToken << " = " << (value * rate) << std::endl;
    }
}