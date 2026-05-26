#ifndef RPN_HPP
#define RPN_HPP

#include <list>
#include <string>

class RPN {
public:
    static long evaluate(const std::string& expression);

private:
    static bool isOperator(const std::string& token);
    static long applyOperator(long left, long right, char op);
};

#endif
