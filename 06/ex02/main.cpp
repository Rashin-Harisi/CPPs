#include "Base.hpp"

int main()
{
    std::srand(static_cast<unsigned int>(std::time(NULL)));

    Base* base = generate();
    identify(*base); // Base& overload
    identify(base);  // Base* overload
    delete base;
    
    return 0;
}