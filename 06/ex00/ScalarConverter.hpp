#pragma once
#ifndef SCALARCONVERTER_HPP
#define SCALARCONVERTER_HPP

#include <iostream>
#include <string>
#include <cctype>
#include <climits>
#include <limits>
#include <cfloat>
#include <sstream>
#include <iomanip>
#include <cstdlib>


class ScalarConverter
{
private: // add them to private to avoid making object form the class by users
    ScalarConverter();
    ScalarConverter(const ScalarConverter &other);
    ScalarConverter &operator=(const ScalarConverter &other);
    ~ScalarConverter();
    
public:
    static void convert(const std::string &input);
    // use refrence to avoid unneccessary copy(&)
    // and protecting original strign from modification (const)
};

#endif