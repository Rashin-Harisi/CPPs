#include "Intern.hpp"
#include "Bureaucrat.hpp"

#include <iostream>
#include <fstream>
#include <string>
#include <exception>
#include <cstdlib>
#include <ctime>

static int passedTests = 0;
static int failedTests = 0;

void check(const std::string &name, bool passed)
{
    if (passed)
    {
        std::cout << "\033[32m[PASS]\033[0m " << name << '\n';
        ++passedTests;
    }
    else
    {
        std::cout << "\033[31m[FAIL]\033[0m " << name << '\n';
        ++failedTests;
    }
}

void testForm(Intern &intern, const std::string &name,
              const std::string &target, int signGrade, int executeGrade)
{
    std::cout << "\n=====Create " << name << "=====\n";

    AForm *form = NULL;

    try
    {
        form = intern.makeForm(name, target);

        check("makeForm returns a form", form != NULL);

        if (form == NULL)
            return;

        check("Correct signing grade",
              form->getGradeSigned() == signGrade);

        check("Correct execution grade",
              form->getGradeExecute() == executeGrade);

        check("New form is unsigned", !form->getIsSigned());

        Bureaucrat boss("Boss", 1);

        try
        {
            form->execute(boss);
            check("Unsigned form refuses execution", false);
        }
        catch (const AForm::FormIsNotSigned &e)
        {
            check("Unsigned form throws FormIsNotSigned", true);
            std::cout << "  " << e.what() << '\n';
        }
        catch (const std::exception &e)
        {
            check("Unsigned form throws the correct exception", false);
            std::cerr << e.what() << '\n';
        }

        boss.signForm(*form);

        check("Bureaucrat can sign the created form",
              form->getIsSigned());

        std::cout << "Executing for target: " << target << '\n';

        // Direct call lets this test detect execution exceptions.
        form->execute(boss);
        check("Signed form executes through AForm pointer", true);
    }
    catch (const std::exception &e)
    {
        check("Unexpected exception during form test", false);
        std::cerr << e.what() << '\n';
    }

    delete form;
}

int main(void)
{
    std::srand(static_cast<unsigned int>(std::time(NULL)));

    Intern intern;

    testForm(intern, "shrubbery creation", "intern_garden", 145, 137);
    testForm(intern, "robotomy request", "Bender", 72, 45);
    testForm(intern, "presidential pardon", "Arthur Dent", 25, 5);

    {
        std::cout << "\n=====Shrubbery file=====\n";

        std::ifstream file("intern_garden_shrubbery");

        check("Target determines shrubbery filename", file.is_open());

        std::string content;
        char c;

        while (file.get(c))
            content += c;

        check("Shrubbery file contains text", !content.empty());

        // File is kept so you can inspect the ASCII trees.
    }

    {
        std::cout << "\n=====Unknown form names=====\n";

        const std::string names[4] = {
            "unknown form",
            "",
            "robotomy",
            "Robotomy Request"
        };

        for (int i = 0; i < 4; ++i)
        {
            AForm *form = NULL;

            try
            {
                form = intern.makeForm(names[i], "Test target");

                check("Unknown name returns NULL: [" + names[i] + "]",
                      form == NULL);
            }
            catch (const std::exception &e)
            {
                check("Expected NULL policy for unknown name", false);
                std::cerr << e.what() << '\n';
            }

            // Also avoids a leak if an invalid name was wrongly accepted.
            delete form;
        }
    }

    {
        std::cout << "\n=====Independent form instances=====\n";

        AForm *first = NULL;
        AForm *second = NULL;

        try
        {
            first = intern.makeForm("presidential pardon", "First person");
            second = intern.makeForm("presidential pardon", "Second person");

            check("Both forms were created",
                  first != NULL && second != NULL);

            if (first != NULL && second != NULL)
            {
                check("Each request creates a different object",
                      first != second);

                Bureaucrat boss("Boss", 1);
                boss.signForm(*first);

                check("Signing first does not sign second",
                      first->getIsSigned() && !second->getIsSigned());

                boss.signForm(*second);

                std::cout << "Expected target: First person\n";
                boss.executeForm(*first);

                std::cout << "Expected target: Second person\n";
                boss.executeForm(*second);
            }
        }
        catch (const std::exception &e)
        {
            check("Independent forms: unexpected exception", false);
            std::cerr << e.what() << '\n';
        }

        delete first;
        delete second;
    }

    {
        std::cout << "\n=====Form outlives Intern=====\n";

        AForm *form = NULL;

        try
        {
            {
                Intern temporaryIntern;
                form = temporaryIntern.makeForm(
                    "presidential pardon", "Trillian");
            } // temporaryIntern is destroyed here.

            check("Form was created", form != NULL);

            if (form != NULL)
            {
                Bureaucrat boss("Boss", 1);

                form->beSigned(boss);
                form->execute(boss);

                check("Form remains usable after Intern destruction",
                      form->getIsSigned());
            }
        }
        catch (const std::exception &e)
        {
            check("Form lifetime: unexpected exception", false);
            std::cerr << e.what() << '\n';
        }

        delete form;
    }

    std::cout << "\n=====Test summary=====\n";
    std::cout << "Passed: " << passedTests << '\n';
    std::cout << "Failed: " << failedTests << '\n';

    return failedTests == 0 ? 0 : 1;
}