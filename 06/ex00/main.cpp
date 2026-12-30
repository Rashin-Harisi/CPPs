
#include "ScalarConverter.hpp"

int main(int argc, char **argv)
{
    if (argc != 2)
        std::cout << "correct usage like : ./convert 42.0f\n0";
    ScalarConverter::convert(argv[1]);
    return(0);
}


/*
#include "ScalarConverter.hpp"
#include <iostream>
#include <string>

static void runTest(const std::string& input)
{
    std::cout << "\nInput: \"" << input << "\"" << std::endl;
    ScalarConverter::convert(input);
}

static void printSection(const std::string& title)
{
    std::cout << "\n========================================"
        << std::endl;
    std::cout << title << std::endl;
    std::cout << "========================================"
        << std::endl;
}

int main()
{
    printSection("01 - Valid Characters");

    runTest("a");
    runTest("Z");
    runTest("*");
    runTest(" ");
    runTest("!");
    runTest("f");
    runTest("+");
    runTest("-");
    runTest(".");

    printSection("02 - Valid Integers");

    runTest("0");
    runTest("1");
    runTest("-1");
    runTest("42");
    runTest("-42");
    runTest("+42");
    runTest("65");
    runTest("9");
    runTest("00042");
    runTest("-0");
    runTest("+0");

    printSection("03 - Character Displayability Boundaries");

    runTest("30");
    runTest("31");
    runTest("32");
    runTest("33");

    runTest("125");
    runTest("126");
    runTest("127");
    runTest("128");

    printSection("04 - Character Range Boundaries");

    runTest("-130");
    runTest("-129");
    runTest("-128");
    runTest("-127");

    runTest("126");
    runTest("127");
    runTest("128");
    runTest("129");

    runTest("255");
    runTest("256");

    printSection("05 - Integer Range Boundaries");

    runTest("-2147483649");
    runTest("-2147483648");
    runTest("-2147483647");

    runTest("2147483646");
    runTest("2147483647");
    runTest("2147483648");

    runTest("999999999999999999999999999999");
    runTest("-999999999999999999999999999999");

    printSection("06 - Valid Floats");

    runTest("0.0f");
    runTest("-0.0f");
    runTest("+0.0f");
    runTest("42.0f");
    runTest("42.5f");
    runTest("-42.5f");
    runTest("+42.5f");
    runTest("4.2f");
    runTest(".5f");
    runTest("-.5f");
    runTest("42.f");
    runTest("00042.50f");
    runTest("0.000001f");

    printSection("07 - Valid Doubles");

    runTest("0.0");
    runTest("-0.0");
    runTest("+0.0");
    runTest("42.0");
    runTest("42.5");
    runTest("-42.5");
    runTest("+42.5");
    runTest("4.2");
    runTest(".5");
    runTest("-.5");
    runTest("42.");
    runTest("00042.50");
    runTest("0.000001");

    printSection("08 - Fractional Truncation");

    runTest("65.9f");
    runTest("65.9");
    runTest("65.1f");
    runTest("65.1");

    runTest("-42.9f");
    runTest("-42.9");

    runTest("0.9f");
    runTest("-0.9f");
    runTest("0.9");
    runTest("-0.9");

    printSection("09 - Float to Char Boundaries");

    runTest("31.9f");
    runTest("32.0f");
    runTest("32.1f");

    runTest("126.9f");
    runTest("127.0f");
    runTest("127.9f");
    runTest("128.0f");

    runTest("-127.9f");
    runTest("-128.0f");
    runTest("-128.9f");
    runTest("-129.0f");

    printSection("10 - Double to Char Boundaries");

    runTest("31.9");
    runTest("32.0");
    runTest("32.1");

    runTest("126.9");
    runTest("127.0");
    runTest("127.9");
    runTest("128.0");

    runTest("-127.9");
    runTest("-128.0");
    runTest("-128.9");
    runTest("-129.0");

    printSection("11 - Float to Int Boundaries");

    runTest("2147483520.0f");
    runTest("2147483646.0f");
    runTest("2147483647.0f");
    runTest("2147483648.0f");
    runTest("2147483904.0f");

    runTest("-2147483520.0f");
    runTest("-2147483648.0f");
    runTest("-2147483649.0f");
    runTest("-2147483904.0f");

    printSection("12 - Double to Int Boundaries");

    runTest("2147483646.9");
    runTest("2147483647.0");
    runTest("2147483647.9");
    runTest("2147483648.0");

    runTest("-2147483647.9");
    runTest("-2147483648.0");
    runTest("-2147483648.9");
    runTest("-2147483649.0");

    printSection("13 - Precision Loss");

    runTest("16777215");
    runTest("16777216");
    runTest("16777217");
    runTest("16777218");

    runTest("16777217.0f");
    runTest("16777217.0");

    runTest("4.2f");
    runTest("4.2");

    runTest("0.123456789123456789f");
    runTest("0.123456789123456789");

    runTest("9007199254740991.0");
    runTest("9007199254740992.0");
    runTest("9007199254740993.0");

    printSection("14 - Float Range and Overflow");

    runTest("340282346638528859811704183484516925440.0f");
    runTest("-340282346638528859811704183484516925440.0f");

    runTest("350000000000000000000000000000000000000.0f");
    runTest("-350000000000000000000000000000000000000.0f");

    printSection("15 - Double to Float Range");

    runTest("340282346638528859811704183484516925440.0");
    runTest("-340282346638528859811704183484516925440.0");

    runTest("350000000000000000000000000000000000000.0");
    runTest("-350000000000000000000000000000000000000.0");

    printSection("16 - Double Overflow");

    runTest(std::string(310, '9') + ".0");
    runTest("-" + std::string(310, '9') + ".0");

    printSection("17 - Very Small Values and Underflow");

    runTest("0." + std::string(39, '0') + "1f");
    runTest("0." + std::string(44, '0') + "1f");
    runTest("0." + std::string(50, '0') + "1f");

    runTest("0." + std::string(49, '0') + "1");
    runTest("0." + std::string(309, '0') + "1");
    runTest("0." + std::string(399, '0') + "1");

    printSection("18 - Pseudo Literals");

    runTest("nan");
    runTest("nanf");
    runTest("+inf");
    runTest("-inf");
    runTest("+inff");
    runTest("-inff");

    printSection("19 - Invalid Inputs");

    runTest("");
    runTest("abc");
    runTest("hello");
    runTest("42abc");
    runTest("abc42");

    runTest("++42");
    runTest("--42");
    runTest("+-42");
    runTest("-+42");
    runTest("4-2");
    runTest("4+2");

    runTest("42..0");
    runTest("42..0f");
    runTest("1.2.3");
    runTest("1.2.3f");
    runTest("..");
    runTest(".f");
    runTest("+.");
    runTest("-.");

    runTest("42f");
    runTest("42ff");
    runTest("42.0ff");
    runTest("42.0F");
    runTest("f42.0");
    runTest("42.0f5");

    runTest("nanff");
    runTest("+nan");
    runTest("-nan");
    runTest("++inf");
    runTest("--inf");
    runTest("infinity");

    printSection("20 - Whitespace and Non-printable Inputs");

    runTest(" 42");
    runTest("42 ");
    runTest(" 42 ");
    runTest("4 2");
    runTest("42.0 f");
    runTest("  ");
    runTest("\t");
    runTest("\n");
    runTest("\r");
    runTest("\t42");
    runTest("42\n");
    runTest(std::string(1, '\0'));

    printSection("21 - Unsupported Numeric Notations");

    runTest("0x2A");
    runTest("0b101010");
    runTest("1e3");
    runTest("1e-3");
    runTest("1.5e3f");
    runTest("1.5E3");
    runTest("inf");
    runTest("inff");

    printSection("END OF TESTS");

    //std::cout << "CHAR_MIN: " << CHAR_MIN << std::endl;
    //std::cout << "CHAR_MAX: " << CHAR_MAX << std::endl;

    return 0;
}
*/