#include "Base.hpp"
#include "A.hpp"
#include "B.hpp"
#include "C.hpp"

Base* generate(void)
{
    Base* base;
    int randomNumber = std::rand() % 3;
    if (randomNumber == 0)
        base = new A;
    else if (randomNumber == 1)
        base = new B;
    else
        base = new C;
    return base;
}