#include "Serializer.hpp"

int main()
{
    Data test;
    test.name = "John";
    test.age = 25;

    std::cout << "Address of Data struct: " << &test << std::endl;
    uintptr_t add = Serializer::serialize(&test);
    Data* ptr = Serializer::deserialize(add);
    std::cout << "Address of Data struct from Serializer class: " << ptr << std::endl;


    std::cout << "===============================\n";
    std::cout << "Same address: " << (ptr == &test) << std::endl;
    std::cout << "Name: " << ptr->name << std::endl;
    std::cout << "Age: " << ptr->age << std::endl;

    return 0;
}