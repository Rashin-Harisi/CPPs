#include "Bureaucrat.hpp"
#include "AForm.hpp"
#include "ShrubberyCreationForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "PresidentialPardonForm.hpp"

#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <cstdio>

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

/*
 * This function receives every form through an AForm reference.
 * execute() must dispatch to the correct child implementation.
 */
void testPermissions(AForm &form, int signingGrade, int executionGrade)
{
    std::cout << "\n===== " << form.getName() << " =====\n";

    check("Correct signing grade",
          form.getGradeSigned() == signingGrade);

    check("Correct execution grade",
          form.getGradeExecute() == executionGrade);

    check("New form starts unsigned", !form.getIsSigned());

    // Even the highest-ranking bureaucrat cannot execute an unsigned form.
    Bureaucrat boss("Boss", 1);

    try
    {
        form.execute(boss);
        check("Unsigned form must refuse execution", false);
    }
    catch (const AForm::FormIsNotSigned &e)
    {
        check("Unsigned form throws FormIsNotSigned", true);
        std::cout << "  " << e.what() << '\n';
    }
    catch (const std::exception &e)
    {
        check("Unsigned form: correct exception type", false);
        std::cerr << e.what() << '\n';
    }

    // Signing boundary: one grade below the required rank.
    Bureaucrat weakSigner("Weak signer", signingGrade + 1);

    try
    {
        form.beSigned(weakSigner);
        check("Insufficient signing grade must be refused", false);
    }
    catch (const AForm::GradeTooLowException &e)
    {
        check("Insufficient signing grade throws GradeTooLowException",
              true);
        std::cout << "  " << e.what() << '\n';
    }
    catch (const std::exception &e)
    {
        check("Signing: correct exception type", false);
        std::cerr << e.what() << '\n';
    }

    check("Failed signing leaves form unsigned", !form.getIsSigned());

    // Signing boundary: exactly the required grade.
    Bureaucrat signer("Exact signer", signingGrade);

    try
    {
        form.beSigned(signer);
        check("Exact signing grade is accepted", form.getIsSigned());
    }
    catch (const std::exception &e)
    {
        check("Exact signing grade is accepted", false);
        std::cerr << e.what() << '\n';
    }

    // Execution boundary: one grade below the required rank.
    Bureaucrat weakExecutor("Weak executor", executionGrade + 1);

    try
    {
        form.execute(weakExecutor);
        check("Insufficient execution grade must be refused", false);
    }
    catch (const AForm::GradeTooLowException &e)
    {
        check("Insufficient execution grade throws GradeTooLowException",
              true);
        std::cout << "  " << e.what() << '\n';
    }
    catch (const std::exception &e)
    {
        check("Execution: correct exception type", false);
        std::cerr << e.what() << '\n';
    }

    check("Failed execution preserves signed status",
          form.getIsSigned());

    // Execution boundary: exactly the required grade.
    Bureaucrat exactExecutor("Exact executor", executionGrade);

    try
    {
        form.execute(exactExecutor);
        check("Exact execution grade is accepted", true);
    }
    catch (const std::exception &e)
    {
        check("Exact execution grade is accepted", false);
        std::cerr << e.what() << '\n';
    }

    // A higher rank must also be accepted.
    Bureaucrat strongExecutor("Strong executor", executionGrade - 1);

    try
    {
        form.execute(strongExecutor);
        check("Higher execution rank is accepted", true);
    }
    catch (const std::exception &e)
    {
        check("Higher execution rank is accepted", false);
        std::cerr << e.what() << '\n';
    }
}

void testCopiedState(const AForm &source, const AForm &copied)
{
    check("Copy constructor copies base attributes",
          copied.getName() == source.getName()
          && copied.getIsSigned() == source.getIsSigned()
          && copied.getGradeSigned() == source.getGradeSigned()
          && copied.getGradeExecute() == source.getGradeExecute());
}

int main(void)
{
    std::srand(static_cast<unsigned int>(std::time(NULL)));

    /*
     * Abstract-class test:
     * Uncomment this line separately: compilation must fail.
     *
     * AForm impossible;
     */

    try
    {
        {
            ShrubberyCreationForm form("cpp05_garden");
            testPermissions(form, 145, 137);

            std::ifstream file("cpp05_garden_shrubbery");

            check("Shrubbery file exists", file.is_open());

            std::string content;
            char c;

            while (file.get(c))
                content += c;

            check("Shrubbery file contains text", !content.empty());

            file.close();

            // Remove only this test's generated file.
            //std::remove("cpp05_garden_shrubbery");
        }

        {
            RobotomyRequestForm form("Bender");
            testPermissions(form, 72, 45);

            std::cout << "\n=====Repeated robotomy=====\n";
            std::cout << "Observe success and failure messages.\n";
            std::cout << "Robotomy failure is a normal result, "
                      << "not an exception.\n";

            Bureaucrat boss("Boss", 1);

            for (int i = 0; i < 10; ++i)
                boss.executeForm(form);
        }

        {
            PresidentialPardonForm form("Arthur Dent");
            testPermissions(form, 25, 5);
        }

        {
            std::cout << "\n=====Bureaucrat wrappers=====\n";

            PresidentialPardonForm form("Ford Prefect");
            Bureaucrat boss("Boss", 1);
            Bureaucrat junior("Junior", 150);

            // These methods should print failure messages and return normally.
            boss.executeForm(form);
            check("executeForm handles unsigned-form exception",
                  !form.getIsSigned());

            junior.signForm(form);
            check("signForm handles insufficient signing grade",
                  !form.getIsSigned());

            boss.signForm(form);
            check("signForm signs with sufficient rank",
                  form.getIsSigned());

            junior.executeForm(form);
            check("executeForm returns after insufficient-grade error",
                  form.getIsSigned());

            boss.executeForm(form);
            // Expected message: Boss executed <form name>.
        }

        {
            std::cout << "\n=====Shrubbery copies=====\n";

            Bureaucrat boss("Boss", 1);
            ShrubberyCreationForm source("cpp05_copy");
            source.beSigned(boss);

            ShrubberyCreationForm copied(source);
            testCopiedState(source, copied);

            ShrubberyCreationForm assigned("cpp05_old");
            assigned = source;

            check("Assignment copies signed status",
                  assigned.getIsSigned());

            // Delete any previous output before checking target copying.
            std::remove("cpp05_copy_shrubbery");
            assigned.execute(boss);

            {
                std::ifstream file("cpp05_copy_shrubbery");
                check("Assignment copies shrubbery target",
                      file.is_open());
            }

            std::remove("cpp05_copy_shrubbery");

            ShrubberyCreationForm unsignedForm("cpp05_unsigned");
            assigned = unsignedForm;

            check("Assignment also copies unsigned status",
                  !assigned.getIsSigned());
        }

        {
            std::cout << "\n=====Robotomy copies=====\n";

            Bureaucrat boss("Boss", 1);
            RobotomyRequestForm source("Original robot");
            source.beSigned(boss);

            RobotomyRequestForm copied(source);
            testCopiedState(source, copied);

            RobotomyRequestForm assigned("Old robot");
            assigned = source;

            check("Robotomy assignment copies signed status",
                  assigned.getIsSigned());

            std::cout << "Both executions should refer to Original robot:\n";
            copied.execute(boss);
            assigned.execute(boss);
        }

        {
            std::cout << "\n=====Presidential copies=====\n";

            Bureaucrat boss("Boss", 1);
            PresidentialPardonForm source("Original person");
            source.beSigned(boss);

            PresidentialPardonForm copied(source);
            testCopiedState(source, copied);

            PresidentialPardonForm assigned("Old person");
            assigned = source;

            check("Presidential assignment copies signed status",
                  assigned.getIsSigned());

            std::cout << "Both messages should pardon Original person:\n";
            copied.execute(boss);
            assigned.execute(boss);
        }

        {
            std::cout << "\n=====File creation failure=====\n";
            std::cout << "Precondition: cpp05_missing_directory "
                      << "must not exist.\n";

            Bureaucrat boss("Boss", 1);
            ShrubberyCreationForm form("cpp05_missing_directory/tree");
            form.beSigned(boss);

            try
            {
                form.execute(boss);
                check("File creation failure throws an exception", false);
            }
            catch (const std::exception &e)
            {
                check("File creation failure throws an exception", true);
                std::cout << "  " << e.what() << '\n';
            }
        }

        {
            std::cout << "\n=====Delete through base pointer=====\n";

            AForm *form = new PresidentialPardonForm("Trillian");
            delete form;

            std::cout << "Deletion finished. Check destructor messages "
                      << "and Valgrind results.\n";
        }
    }
    catch (const std::exception &e)
    {
        check("Unexpected exception interrupted the tests", false);
        std::cerr << e.what() << '\n';
    }
    catch (...)
    {
        check("Unexpected non-standard exception", false);
    }

    std::cout << "\n=====Test summary=====\n";
    std::cout << "Passed: " << passedTests << '\n';
    std::cout << "Failed: " << failedTests << '\n';

    return failedTests == 0 ? 0 : 1;
}