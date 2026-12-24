#include "Bureaucrat.hpp"
#include "Form.hpp"
#include <iostream>
#include <exception>
#include <string>

static int passedTests = 0;
static int failedTests = 0;

void check(const std::string &testName, bool passed)
{
    if (passed)
    {
        std::cout << "\033[32m[PASS]\033[0m "
                  << testName << std::endl;
        ++passedTests;
    }
    else
    {
        std::cout << "\033[31m[FAIL]\033[0m "
                  << testName << std::endl;
        ++failedTests;
    }
}

int main(void)
{
    {
        std::cout << "\n=====Sign ability=====\n";

        try
        {
            Form form1("First", 70, 20);
            Bureaucrat person1("John", 69);

            person1.signForm(form1);

            check("Grade 69 can sign a form requiring grade 70",
                  form1.getIsSigned());
        }
        catch (const std::exception &e)
        {
            check("Grade 69 signing: unexpected exception", false);
            std::cerr << e.what() << '\n';
        }

        try
        {
            Form form2("Second", 70, 20);
            Bureaucrat person2("David", 70);

            person2.signForm(form2);

            check("Grade 70 can sign a form requiring grade 70",
                  form2.getIsSigned());
        }
        catch (const std::exception &e)
        {
            check("Grade 70 signing: unexpected exception", false);
            std::cerr << e.what() << '\n';
        }

        try
        {
            Form form3("Third", 70, 20);
            Bureaucrat person3("John", 71);

            person3.signForm(form3);

            check("Grade 71 cannot sign a form requiring grade 70",
                  !form3.getIsSigned());
        }
        catch (const std::exception &e)
        {
            check("signForm should handle the signing exception", false);
            std::cerr << e.what() << '\n';
        }
    }

    {
        std::cout << "\n=====Directly sign=====\n";

        Form form("Test", 50, 30);
        Bureaucrat p("John", 51);

        try
        {
            form.beSigned(p);
            check("beSigned throws GradeTooLowException for grade 51",
                  false);
        }
        catch (const Form::GradeTooLowException &e)
        {
            check("beSigned throws GradeTooLowException for grade 51",
                  true);
            std::cout << "  Reason: " << e.what() << std::endl;
        }
        catch (const std::exception &e)
        {
            check("beSigned throws the correct exception type", false);
            std::cerr << e.what() << '\n';
        }

        check("Failed signing leaves the form unsigned",
              !form.getIsSigned());
    }

    {
        std::cout << "\n=====Create Valid and Invalid Form=====\n";

        try
        {
            Form form1("Test1", 150, 150);

            check("Grades (150, 150): form is created correctly",
                  form1.getName() == "Test1"
                  && form1.getGradeSigned() == 150
                  && form1.getGradeExecute() == 150
                  && !form1.getIsSigned());
        }
        catch (const std::exception &e)
        {
            check("Grades (150, 150): unexpected exception", false);
            std::cerr << e.what() << '\n';
        }

        try
        {
            Form form2("Test2", 149, 149);

            check("Grades (149, 149): form is created correctly",
                  form2.getGradeSigned() == 149
                  && form2.getGradeExecute() == 149
                  && !form2.getIsSigned());
        }
        catch (const std::exception &e)
        {
            check("Grades (149, 149): unexpected exception", false);
            std::cerr << e.what() << '\n';
        }

        try
        {
            Form form3("Test3", 2, 2);

            check("Grades (2, 2): form is created correctly",
                  form3.getGradeSigned() == 2
                  && form3.getGradeExecute() == 2
                  && !form3.getIsSigned());
        }
        catch (const std::exception &e)
        {
            check("Grades (2, 2): unexpected exception", false);
            std::cerr << e.what() << '\n';
        }

        try
        {
            Form form4("Test4", 1, 1);

            check("Grades (1, 1): form is created correctly",
                  form4.getGradeSigned() == 1
                  && form4.getGradeExecute() == 1
                  && !form4.getIsSigned());
        }
        catch (const std::exception &e)
        {
            check("Grades (1, 1): unexpected exception", false);
            std::cerr << e.what() << '\n';
        }

        try
        {
            Form form5("Test5", 0, 0);
            check("Grades (0, 0): invalid form was accepted", false);
        }
        catch (const Form::GradeTooHighException &e)
        {
            check("Grades (0, 0): GradeTooHighException", true);
            std::cout << "  Reason: " << e.what() << std::endl;
        }
        catch (const std::exception &e)
        {
            check("Grades (0, 0): wrong exception type", false);
            std::cerr << e.what() << '\n';
        }

        try
        {
            Form form6("Test6", 151, 151);
            check("Grades (151, 151): invalid form was accepted", false);
        }
        catch (const Form::GradeTooLowException &e)
        {
            check("Grades (151, 151): GradeTooLowException", true);
            std::cout << "  Reason: " << e.what() << std::endl;
        }
        catch (const std::exception &e)
        {
            check("Grades (151, 151): wrong exception type", false);
            std::cerr << e.what() << '\n';
        }

        try
        {
            Form form7("Test7", 20, 151);
            check("Grades (20, 151): invalid execution grade was accepted",
                  false);
        }
        catch (const Form::GradeTooLowException &e)
        {
            check("Grades (20, 151): GradeTooLowException", true);
            std::cout << "  Reason: " << e.what() << std::endl;
        }
        catch (const std::exception &e)
        {
            check("Grades (20, 151): wrong exception type", false);
            std::cerr << e.what() << '\n';
        }

        try
        {
            Form form8("Test8", 151, 20);
            check("Grades (151, 20): invalid signing grade was accepted",
                  false);
        }
        catch (const Form::GradeTooLowException &e)
        {
            check("Grades (151, 20): GradeTooLowException", true);
            std::cout << "  Reason: " << e.what() << std::endl;
        }
        catch (const std::exception &e)
        {
            check("Grades (151, 20): wrong exception type", false);
            std::cerr << e.what() << '\n';
        }

        try
        {
            Form form9("Test9", 0, 20);
            check("Grades (0, 20): invalid signing grade was accepted",
                  false);
        }
        catch (const Form::GradeTooHighException &e)
        {
            check("Grades (0, 20): GradeTooHighException", true);
            std::cout << "  Reason: " << e.what() << std::endl;
        }
        catch (const std::exception &e)
        {
            check("Grades (0, 20): wrong exception type", false);
            std::cerr << e.what() << '\n';
        }

        try
        {
            Form form10("Test10", 20, 0);
            check("Grades (20, 0): invalid execution grade was accepted",
                  false);
        }
        catch (const Form::GradeTooHighException &e)
        {
            check("Grades (20, 0): GradeTooHighException", true);
            std::cout << "  Reason: " << e.what() << std::endl;
        }
        catch (const std::exception &e)
        {
            check("Grades (20, 0): wrong exception type", false);
            std::cerr << e.what() << '\n';
        }
    }

    {
        std::cout << "\n=====Copy and Copy assignment=====\n";

        Form form1("Test1", 20, 30);
        Bureaucrat p("Tester", 10);
        p.signForm(form1);

        check("Source form is signed", form1.getIsSigned());

        Form form2;

        const std::string originalName = form2.getName();
        const int originalGradeSigned = form2.getGradeSigned();
        const int originalGradeExecute = form2.getGradeExecute();

        check("Default form starts unsigned", !form2.getIsSigned());

        form2 = form1;

        check("Assignment copies signed status",
              form2.getIsSigned() == form1.getIsSigned());

        check("Assignment preserves destination name and grades",
              form2.getName() == originalName
              && form2.getGradeSigned() == originalGradeSigned
              && form2.getGradeExecute() == originalGradeExecute);

        Form form3(form1);

        check("Copy constructor copies all attributes",
              form3.getName() == form1.getName()
              && form3.getGradeSigned() == form1.getGradeSigned()
              && form3.getGradeExecute() == form1.getGradeExecute()
              && form3.getIsSigned() == form1.getIsSigned());

        Form form4("Test4", 20, 50);
        Form form5("Test5", 40, 60);
        Bureaucrat p2("Tester2", 10);

        form4.beSigned(p2);

        check("Before assignment: source signed, destination unsigned",
              form4.getIsSigned() && !form5.getIsSigned());

        form5 = form4;

        check("Assignment changes destination status to signed",
              form5.getIsSigned());

        check("Assignment preserves Test5 name and grades",
              form5.getName() == "Test5"
              && form5.getGradeSigned() == 40
              && form5.getGradeExecute() == 60);

        // Check the opposite direction: true becomes false.
        Form unsignedForm("Unsigned", 10, 15);
        form5 = unsignedForm;

        check("Assignment from unsigned form clears signed status",
              !form5.getIsSigned());

        check("Unsigned assignment also preserves name and grades",
              form5.getName() == "Test5"
              && form5.getGradeSigned() == 40
              && form5.getGradeExecute() == 60);
    }

    std::cout << "\n=====Test summary=====\n";
    std::cout << "Passed: " << passedTests << std::endl;
    std::cout << "Failed: " << failedTests << std::endl;

    return failedTests == 0 ? 0 : 1;
}