#include "Bureaucrat.hpp"


int main(void)
{
    Bureaucrat persone1("John", 1);
    try
    {
        persone1.increment();
        std::cout << persone1 << std::endl;
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }

    


    return 0;
}