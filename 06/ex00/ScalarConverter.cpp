#include "ScalarConverter.hpp"

// the difference between static member functions and standalone static function 

enum Types
{
    CHAR,
    INT,
    FLOAT,
    DOUBLE,
    INVALID,
    PSEUDO
};

ScalarConverter::ScalarConverter()
{
}

ScalarConverter::ScalarConverter(const ScalarConverter &other)
{
    (void)other;
}

ScalarConverter &ScalarConverter::operator=(const ScalarConverter
 &other)
{
    (void)other;
    return *this;
}

ScalarConverter::~ScalarConverter()
{
}

static bool isInt(const std::string& input)
{
    size_t index = 0;
    if (input[index] == '+' || input[index] == '-' )
        index++;
    if (index == input.length())
        return false;
    while (index < input.length())
    {
        if (!std::isdigit(static_cast<unsigned char>(input[index])))
            return false;
        index++;
    }
    return true;
}

static bool isFloat(const std::string& input)
{
    size_t index = 0;
    int dotCount = 0;
    size_t digits = 0;

    if (input[index] == '+' || input[index] == '-' )
        index++;
    if (index == input.length())
        return false;
    while (index < input.length() - 1)
    {
        if (std::isdigit(static_cast<unsigned char>(input[index])))
            digits++;
        else if (input[index] == '.')
            dotCount++;
        else
            return false;
        index++;

    }
    if (input[index] == 'f' && dotCount == 1 && digits >= 1 )
        return true;
    return false;
}

static bool isDouble(const std::string& input)
{
    size_t index = 0;
    int dotCount = 0;
    size_t digits = 0;

    if (input[index] == '+' || input[index] == '-' )
        index++;
    if (index == input.length())
        return false;
    while (index < input.length())
    {
        if (std::isdigit(static_cast<unsigned char>(input[index])))
            digits++;
        else if (input[index] == '.')
            dotCount++;
        else
            return false;
        index++;

    }
    if (dotCount == 1 && digits >= 1 )
        return true;
    return false;
}

/*
to avoid repeating code we can use this block for cheching float values, DRY rinciple(Do not Repeat Yourself)
static bool isFloat(const std::string& input)
{
    if (input.length() < 2)
        return false;

    if (input[input.length() - 1] != 'f')
        return false;

    return isDouble(input.substr(0, input.length() - 1));
}
*/
static Types detectType(const std::string& input)
{
    if (input.empty())
        return INVALID;
    if (input == "nan" || input == "nanf" || input == "+inf" || input == "-inf"
        || input == "+inff" || input == "-inff")
        return PSEUDO;
    if (input.length() == 1
        && std::isprint(static_cast<unsigned char>(input[0]))
        && !std::isdigit(static_cast<unsigned char>(input[0])))
        return CHAR;
    if (isInt(input))
        return INT;
    if (isFloat(input))
        return FLOAT;
    if (isDouble(input))
        return DOUBLE;
    return INVALID;
}

static void printResult(const std::string& a, const std::string& b, 
    const std::string& c, const std::string& d)
{
    std::cout << "char: " << a << std::endl;
    std::cout << "int: " << b  << std::endl;
    std::cout << "float: " << c << std::endl;
    std::cout << "double: " << d << std::endl;
}

static void chartConvert(const std::string& input)
{
    std::ostringstream stream;

    std::string stringValue = "'" + input + "'"; // here input is sting and "'" are both sting
    char value = input[0];
    int intValue = static_cast<int>(value);
    stream << intValue;
    std::string intResult = stream.str();
    stream.str("");
    stream.clear();
    float floatValue = static_cast<float>(value);
    stream << std::setprecision(9) << floatValue;
    std::string floatResult = stream.str()+ ".0f";
    stream.str("");
    stream.clear();
    double doubleValue = static_cast<double>(value);
    stream << std::setprecision(17) << doubleValue;
    std::string doubleResult = stream.str() + ".0";
    printResult(stringValue, intResult, floatResult, doubleResult);
}

static void intConvert(const std::string& input)
{
    std::ostringstream stream;
    errno = 0;
    long value = std::strtol(input.c_str(), NULL, 10);
    if (errno == ERANGE || value < INT_MIN || value > INT_MAX)
    {
        printResult("impossible", "impossible", "impossible", "impossible");
        return;
    }
    int intValue = static_cast<int>(value);
    stream << intValue;
    std::string intResult = stream.str();
    stream.str("");
    stream.clear();
    std::string stringValue;
    if (intValue < CHAR_MIN || intValue > CHAR_MAX)
        stringValue = "impossible";
    else if (!std::isprint(static_cast<unsigned char>(value)))
        stringValue = "Non displayable";
    else
        stringValue = "'" + std::string(1, static_cast<char>(intValue)) + "'"; //here char and two strings cannot integrate like in intConvert function
    float floatValue = static_cast<float>(intValue);
    stream << std::setprecision(9) << floatValue;
    std::string floatResult = stream.str();
    if (floatResult.find_first_of(".eE") == std::string::npos) // std::string::npos means: is a special constant indicating that the requested character or substring was not found.
        floatResult += ".0";
    floatResult += "f";
    stream.str("");
    stream.clear();
    double doubleValue = static_cast<double>(intValue);
    stream << std::setprecision(17) << doubleValue;
    std::string doubleResult = stream.str();
    if (doubleResult.find_first_of(".eE") == std::string::npos)
        doubleResult += ".0";
    printResult(stringValue, intResult, floatResult, doubleResult);
}

static void floatConvert(const std::string& input)
{
    std::ostringstream stream;
    std::istringstream inputStream(input);
    float value;
    inputStream >> value; // the conversion happen here
    if (inputStream.fail())
    {
        printResult("impossible", "impossible", "impossible", "impossible");
        return;
    }
    stream << std::setprecision(9) << value;
    std::string floatResult = stream.str();
    if (floatResult.find_first_of(".eE") == std::string::npos)
        floatResult += ".0";
    floatResult += "f";
    stream.str("");
    stream.clear();
    std::string intResult;
    if (static_cast<double>(value) <= static_cast<double>(INT_MIN) - 1.0 || 
        static_cast<double>(value) >= static_cast<double>(INT_MAX) + 1.0)
        intResult = "impossible";
    else
    {
        int intValue = static_cast<int>(value);
        stream << intValue;
        intResult = stream.str();
        stream.str("");
        stream.clear();
    }
    std::string stringValue;
    if (value <= CHAR_MIN - 1.0 || value >= CHAR_MAX + 1.0)
        stringValue = "impossible";
    else
    {
        char charValue = static_cast<char>(value);
        if (!std::isprint(static_cast<unsigned char>(charValue)))
            stringValue = "Non displayable";
        else
            stringValue = "'" + std::string(1, charValue) + "'";
    }
    double doubleValue = static_cast<double>(value);
    stream << std::setprecision(17) << doubleValue;
    std::string doubleResult = stream.str();
    if (doubleResult.find_first_of(".eE") == std::string::npos)
        doubleResult += ".0";
    printResult(stringValue, intResult, floatResult, doubleResult);
}

static void doubleConvert(const std::string& input)
{
    errno = 0;
    std::ostringstream stream;
    double value = std::strtod(input.c_str(), NULL);
    if (errno == ERANGE)
    {
        printResult("impossible", "impossible", "impossible", "impossible");
        return;
    }
    stream <<  std::setprecision(17) <<  value;
    std::string DoubleResult = stream.str();
    if (DoubleResult.find_first_of(".eE") == std::string::npos)
        DoubleResult += ".0";
    stream.str("");
    stream.clear();
    std::string intResult;
    if (value <= static_cast<double>(INT_MIN) - 1.0 ||
        value >= static_cast<double>(INT_MAX) + 1.0)
        intResult = "impossible";
    else
    {
        int intValue = static_cast<int>(value);
        stream << intValue;
        intResult = stream.str();
        stream.str("");
        stream.clear();
    }
    std::string charResult;
    if (value <= CHAR_MIN - 1.0 ||
        value >= CHAR_MAX + 1.0)
        charResult = "impossible";
    else
    {
        char charValue = static_cast<char>(value);
        if (!std::isprint(static_cast<unsigned char>(charValue)))
            charResult = "Non displayable";
        else
            charResult = "'" + std::string(1,charValue) + "'";
    }
    std::string floatResult;
    if (value < -FLT_MAX || value > FLT_MAX)
        floatResult = "impossible";
    else
    {
        float floatValue = static_cast<float>(value);
        stream << std::setprecision(9) << floatValue;
        floatResult = stream.str();
        if (floatResult.find_first_of(".eE") == std::string::npos)
            floatResult += ".0";
        floatResult += "f";
    }
    printResult(charResult, intResult, floatResult, DoubleResult);
}

static void invalidConvert()
{
    printResult("impossible", "impossible", "impossible", "impossible");
}

static void pseudoConvert(const std::string& input)
{
    std::ostringstream stream;
    float floatValue;
    double doubleValue;

    if (input == "nanf" || input == "+inff" || input == "-inff")
    {
        if (input == "nanf")
            floatValue = std::numeric_limits<float>::quiet_NaN();
        else if (input == "+inff")
            floatValue = std::numeric_limits<float>::infinity();
        else
            floatValue = -std::numeric_limits<float>::infinity();

        doubleValue = static_cast<double>(floatValue);
    }
    else
    {
        if (input == "nan")
            doubleValue = std::numeric_limits<double>::quiet_NaN();
        else if (input == "+inf")
            doubleValue = std::numeric_limits<double>::infinity();
        else
            doubleValue = -std::numeric_limits<double>::infinity();

        floatValue = static_cast<float>(doubleValue);
    }

    std::string floatResult;
    std::string doubleResult;

    if (floatValue != floatValue)
        floatResult = "nanf";
    else if (floatValue < 0)
        floatResult = "-inff";
    else
        floatResult = "+inff";

    if (doubleValue != doubleValue)
        doubleResult = "nan";
    else if (doubleValue < 0)
        doubleResult = "-inf";
    else
        doubleResult = "+inf";

    printResult("impossible", "impossible",
        floatResult, doubleResult);
}


void ScalarConverter::convert(const std::string& input)
{
    Types type;
    type = detectType(input);
    if (type == CHAR)
        chartConvert(input);
    if (type == INT)
        intConvert(input);
    if(type == FLOAT)
        floatConvert(input);
    if (type == DOUBLE)
        doubleConvert(input);
    if (type == INVALID)
        invalidConvert();
    if (type == PSEUDO)
        pseudoConvert(input);
}


/*
    in floatconver function, 
    for example input is = "16777217.0f"
    we use strtod (there is no strtof) and get a double value = 16777217
    when we convert it to the float by static_cast  , we get the float value = 16777216
    and if we convert it to the daouble, we get the double value = 16777216 instead of the origin value, but why?
    remember in each conversion we have to print the target value in other types not the input.
    the difference between float and double in precision is the key 

    feature   | float                   | double
    memory    | 4 bytes                 | 8 bytes
    precision | 6-7 meaningful numbers  | 15-16 meaningful numbers
    range     | smaller                 | bigger 


    std::ostringstream : convert numeric value to string
    std::istringstream : convert string to numeric value => this can be a better solution for float convert 
    .fail() => can check instead of range limitation


    why we change the cast float to double in int limits checking in floatConvert function? 
     INT_MAX = 2147483647
     static_cast<float>(INT_MAX) = 2147483648
     static_cast<double>(INT_MAX) = 2147483647

    why two different casting in char conversion in floatConvert function? 
    The first cast performs the actual scalar conversion required by your exercise. 
    The second cast ensures that you pass a valid argument to std::isprint().



    In invalid function : 
    std::numeric_limits is a class template that provides information
    about numeric data types, including their limitations and special values.
    quiet_NaN() => NaN stands for Not a Number.
    There are two categories of NaN:
        Type	               | Behavior
        Quiet NaN (qNaN)	   | Generally propagates through calculations without raising 
        ====================== |  an invalid-operation exception merely because it is used
        Signaling NaN (sNaN)   | Intended to signal a floating-point invalid-operation 
        ====================== |  exception when used in arithmetic
    infinity() => This function returns a special floating-point value representing positive infinity.
*/