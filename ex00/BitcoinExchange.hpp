#ifndef BITCOINEXCHANGE_HPP
#define BITCOINEXCHANGE_HPP

#include <deque>
#include <fstream>
#include <string>
#include <utility>

typedef std::string string;
typedef std::ifstream FileStream;

void WriteLine(const string& message);

class BitcoinExchange {
private:
    std::deque< std::pair<string, double> > _rates;

    static string trim(const string& value);
    static bool isValidDate(const string& date);
    static bool parseCsvLine(const string& line, string& date, double& rate);
    static bool parseInputLine(const string& line, string& date, string& value);
    static bool toDouble(const string& value, double& result);

    double findRateForDate(const string& date) const;

public:
    BitcoinExchange();
    BitcoinExchange(const BitcoinExchange& other);
    BitcoinExchange& operator=(const BitcoinExchange& other);
    ~BitcoinExchange();

    bool loadDatabase(const string& databasePath);
    void processInputFile(const string& inputPath) const;
};

#endif