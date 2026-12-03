#include "Animal.hpp"
#include "Cat.hpp"
#include "Dog.hpp"
#include <iostream>

void hearAnimal(const Animal &animal)
{
    animal.makeSound();
}

int main()
{
    // Uncomment ONE line at a time.
    // Each must produce a compilation error.
    //
    // Animal animal;
    // Animal *animal = new Animal();

    std::cout << "\n========== CONCRETE CLASSES ==========\n";
    {
        Dog dog;
        Cat cat;

        dog.makeSound();
        cat.makeSound();

        std::cout << "\nThrough Animal references:\n";
        hearAnimal(dog);
        hearAnimal(cat);
    }

    std::cout << "\n========== BASE POINTERS ==========\n";
    {
        const Animal *dog = new Dog();
        const Animal *cat = new Cat();

        std::cout << dog->getType() << '\n';
        std::cout << cat->getType() << '\n';

        dog->makeSound();
        cat->makeSound();

        std::cout << "\nDeleting through Animal pointers:\n";
        delete dog;
        delete cat;
    }

    std::cout << "\n========== ANIMAL ARRAY ==========\n";
    {
        Animal *animals[10];

        for (int i = 0; i < 5; ++i)
            animals[i] = new Dog();

        for (int i = 5; i < 10; ++i)
            animals[i] = new Cat();

        std::cout << "\nExpected: five dog sounds, then five cat sounds\n";

        for (int i = 0; i < 10; ++i)
            animals[i]->makeSound();

        std::cout << "\nDeleting all animals:\n";

        for (int i = 0; i < 10; ++i)
            delete animals[i];
    }

    std::cout << "\n========== TESTS FINISHED ==========\n";
    return 0;
}