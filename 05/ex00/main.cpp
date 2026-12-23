#include "Bureaucrat.hpp"


int main(void)
{
    std::cout << "=====Increment from grade 1=====\n";
    try
    {
        Bureaucrat persone1("John", 1);
        persone1.increment();
        std::cout << persone1 << std::endl;
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }


    std::cout << "=====decrement from grade 150=====\n";
    try
    {
        Bureaucrat persone2("John", 150);
        persone2.decrement();
        std::cout << persone2 << std::endl;
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }
    
    std::cout << "=====Instance with grade 0=====\n";
    try
    {
        Bureaucrat person3("John", 0);
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }
    
    std::cout << "=====Instance with grade 151=====\n";
    try
    {
        Bureaucrat person4("John", 151);
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }

    std::cout << "=====4times increment and see the result=====\n";
    try
    {
        Bureaucrat person5("John", 5);
        for (int i = 0; i < 4; i++)
        {
            person5.increment();
            std::cout << person5 << std::endl;
        }
        person5.increment();
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }

    return 0;
}