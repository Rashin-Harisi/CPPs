#include "Base.hpp"
#include "A.hpp"
#include "B.hpp"
#include "C.hpp"

void identify(Base* p)
{
    A *a = dynamic_cast<A*>(p);
    if (a != NULL)
        std::cout << "A\n";
    B *b = dynamic_cast<B*>(p);
    if (b != NULL)
        std::cout << "B\n"; 
    C *c = dynamic_cast<C*>(p);
    if (c != NULL)
        std::cout << "C\n"; 
}

void identify(Base& p)
{
    try
    {
        (void)dynamic_cast<A &>(p);
        std::cout << "A\n";
        return;
    }
    catch(const std::exception&)
    {}

    try
    {
        (void)dynamic_cast<B &>(p);
        std::cout << "B\n";
        return;
    }
    catch(const std::exception&)
    {}

    try
    {
        (void)dynamic_cast<C &>(p);
        std::cout << "C\n";
        return;
    }
    catch(const std::exception&)
    {}
}