#include "Animal.hpp"
#include "Cat.hpp"
#include "Dog.hpp"
#include <iostream>
#include <string>

void check(const std::string &label, bool passed)
{
    std::cout << (passed ? "[PASS] " : "[FAIL] ")
              << label << '\n';
}

void testDog()
{
    std::cout << "\n========== DOG DEEP COPY ==========\n";

    Dog original;
    original.setIdea(0, "Find a bone");
    original.setIdea(99, "Protect the house");

    // Copy constructor
    Dog copied(original);

    check("Dog: copy constructor copies ideas",
          copied.getIdea(0) == "Find a bone"
          && copied.getIdea(99) == "Protect the house");

    copied.setIdea(0, "Take a nap");

    check("Dog: changing copy does not change original",
          original.getIdea(0) == "Find a bone");

    original.setIdea(99, "Go outside");

    check("Dog: changing original does not change copy",
          copied.getIdea(99) == "Protect the house");

    // Assignment to an object that already has a Brain
    Dog assigned;
    assigned.setIdea(0, "Old idea");
    assigned = original;

    check("Dog: assignment copies current ideas",
          assigned.getIdea(0) == "Find a bone"
          && assigned.getIdea(99) == "Go outside");

    original.setIdea(0, "Eat dinner");

    check("Dog: assigned Brain is independent",
          assigned.getIdea(0) == "Find a bone");

    assigned.setIdea(99, "Stay home");

    check("Dog: changing assigned does not change original",
          original.getIdea(99) == "Go outside");

    // Self-assignment through an alias
    Dog &alias = assigned;
    assigned = alias;

    check("Dog: self-assignment preserves ideas",
          assigned.getIdea(0) == "Find a bone"
          && assigned.getIdea(99) == "Stay home");
}

void testCat()
{
    std::cout << "\n========== CAT DEEP COPY ==========\n";

    Cat original;
    original.setIdea(0, "Chase a mouse");
    original.setIdea(99, "Climb a tree");

    Cat copied(original);

    check("Cat: copy constructor copies ideas",
          copied.getIdea(0) == "Chase a mouse"
          && copied.getIdea(99) == "Climb a tree");

    copied.setIdea(0, "Sleep on the sofa");

    check("Cat: changing copy does not change original",
          original.getIdea(0) == "Chase a mouse");

    original.setIdea(99, "Watch the birds");

    check("Cat: changing original does not change copy",
          copied.getIdea(99) == "Climb a tree");

    Cat assigned;
    assigned.setIdea(0, "Old idea");
    assigned = original;

    check("Cat: assignment copies current ideas",
          assigned.getIdea(0) == "Chase a mouse"
          && assigned.getIdea(99) == "Watch the birds");

    original.setIdea(0, "Eat fish");

    check("Cat: assigned Brain is independent",
          assigned.getIdea(0) == "Chase a mouse");

    assigned.setIdea(99, "Hide in a box");

    check("Cat: changing assigned does not change original",
          original.getIdea(99) == "Watch the birds");

    Cat &alias = assigned;
    assigned = alias;

    check("Cat: self-assignment preserves ideas",
          assigned.getIdea(0) == "Chase a mouse"
          && assigned.getIdea(99) == "Hide in a box");
}

void testLifetime()
{
    std::cout << "\n========== COPY LIFETIME ==========\n";

    Dog survivingDog;
    Cat survivingCat;

    {
        Dog temporaryDog;
        Cat temporaryCat;

        temporaryDog.setIdea(0, "Dog idea survives");
        temporaryCat.setIdea(0, "Cat idea survives");

        survivingDog = temporaryDog;
        survivingCat = temporaryCat;
    } // Original objects and their Brains are destroyed here.

    check("Dog: assigned copy survives original destruction",
          survivingDog.getIdea(0) == "Dog idea survives");

    check("Cat: assigned copy survives original destruction",
          survivingCat.getIdea(0) == "Cat idea survives");
}

void testBounds()
{
    std::cout << "\n========== INDEX BOUNDS ==========\n";

    Dog dog;
    Cat cat;

    dog.setIdea(0, "First dog idea");
    dog.setIdea(99, "Last dog idea");
    cat.setIdea(0, "First cat idea");
    cat.setIdea(99, "Last cat idea");

    check("Dog: valid boundary indices",
          dog.getIdea(0) == "First dog idea"
          && dog.getIdea(99) == "Last dog idea");

    check("Cat: valid boundary indices",
          cat.getIdea(0) == "First cat idea"
          && cat.getIdea(99) == "Last cat idea");

    std::cout << "\nExpected: four setter error messages\n";

    dog.setIdea(-1, "Invalid");
    dog.setIdea(100, "Invalid");
    cat.setIdea(-1, "Invalid");
    cat.setIdea(100, "Invalid");

    // Matches your current getIdea() error-return policy.
    check("Dog: invalid getter indices are rejected",
          dog.getIdea(-1) == "Index is out of range"
          && dog.getIdea(100) == "Index is out of range");

    check("Cat: invalid getter indices are rejected",
          cat.getIdea(-1) == "Index is out of range"
          && cat.getIdea(100) == "Index is out of range");

    check("Dog: invalid writes preserve valid ideas",
          dog.getIdea(0) == "First dog idea"
          && dog.getIdea(99) == "Last dog idea");

    check("Cat: invalid writes preserve valid ideas",
          cat.getIdea(0) == "First cat idea"
          && cat.getIdea(99) == "Last cat idea");
}

void testPolymorphism()
{
    std::cout << "\n========== POLYMORPHISM ==========\n";

    Animal *animals[10];

    for (int i = 0; i < 5; ++i)
        animals[i] = new Dog();

    for (int i = 5; i < 10; ++i)
        animals[i] = new Cat();

    std::cout << "\nExpected: five dog sounds, then five cat sounds\n";

    for (int i = 0; i < 10; ++i)
        animals[i]->makeSound();

    std::cout << "\nDeleting through Animal pointers:\n";

    for (int i = 0; i < 10; ++i)
        delete animals[i];
}

int main()
{
    testDog();
    testCat();
    testLifetime();
    testBounds();
    testPolymorphism();

    return 0;
}