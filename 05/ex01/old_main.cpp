#include "Bureaucrat.hpp"
#include "Form.hpp"


int main(void)
{
    {
        std::cout << "=====Sign ability=====\n";
        try
        {
            Form form1("First",70, 20);
            Bureaucrat person1("John", 69);
            person1.signForm(form1);
            std::cout << "Expected to be signed\n";
            std::cout << form1 << std::endl;
        }
        catch(const std::exception& e)
        {
            std::cerr << e.what() << '\n';
        }

        try
        {
            Form form2("Second",70, 20);
            Bureaucrat person2("David", 70);
            person2.signForm(form2);
            std::cout << "Expected to be signed\n";
            std::cout << form2 << std::endl;
        }
        catch(const std::exception& e)
        {
            std::cerr << e.what() << '\n';
        }
        
        try
        {
            Form form3("third",70, 20);
            Bureaucrat person3("John", 71);
            person3.signForm(form3);
            std::cout << "Expected to not be signed\n";
            std::cout << form3 << std::endl;
        }
        catch(const std::exception& e)
        {
            std::cerr << e.what() << '\n';
        }
    }

    {
        std::cout << "=====Directly sign=====\n";
        Form form("Test", 50, 30);
        Bureaucrat p("John", 51);
        try
        {
            std::cout << "Expected GradeTooLowException\n";
            form.beSigned(p);
        }
        catch (const Form::GradeTooLowException &e)
        {
            std::cout << e.what() << std::endl;
        }
        catch(const std::exception& e)
        {
            std::cerr << e.what() << '\n';
        }
        
    }

    {
        std::cout << "=====Create Valid and Invalid Form=====\n";
        try
        {
            Form form1("Test1", 150, 150);
            std::cout << "Expected to created\n";
            std::cout << form1 << std::endl;
        }
        catch(const std::exception& e)
        {
            std::cerr << e.what() << '\n';
        }
        
        try
        {
            Form form2("Test2", 149, 149);
            std::cout << "Expected to created\n";
            std::cout << form2 << std::endl;
        }
        catch(const std::exception& e)
        {
            std::cerr << e.what() << '\n';
        }

        try
        {
            Form form3("Test3", 2, 2);
            std::cout << "Expected to created\n";
            std::cout << form3 << std::endl;
        }
        catch(const std::exception& e)
        {
            std::cerr << e.what() << '\n';
        }

        try
        {
            Form form4("Test4", 1, 1);
            std::cout << "Expected to created\n";
            std::cout << form4 << std::endl;
        }
        catch(const std::exception& e)
        {
            std::cerr << e.what() << '\n';
        }

        try
        {
            std::cout << "Expected to not created\n";
            Form form5("Test5", 0, 0);
            std::cout << form5 << std::endl;
        }
        catch (const Form::GradeTooHighException &e)
        {
            std::cout << e.what() << std::endl;
        }
        catch(const std::exception& e)
        {
            std::cerr << e.what() << '\n';
        }

        try
        {
            std::cout << "Expected to not created\n";
            Form form6("Test6", 151, 151);
            std::cout << form6 << std::endl;
        }
        catch (const Form::GradeTooLowException &e)
        {
            std::cout << e.what() << std::endl;
        }
        catch(const std::exception& e)
        {
            std::cerr << e.what() << '\n';
        }

        try
        {
            std::cout << "Expected to not created\n";
            Form form7("Test7", 20, 151);
            std::cout << form7 << std::endl;
        }
        catch (const Form::GradeTooLowException &e)
        {
            std::cout << e.what() << std::endl;
        }
        catch(const std::exception& e)
        {
            std::cerr << e.what() << '\n';
        }

        try
        {
            std::cout << "Expected to not created\n";
            Form form8("Test8", 151, 20);
            std::cout << form8 << std::endl;
        }
        catch (const Form::GradeTooLowException &e)
        {
            std::cout << e.what() << std::endl;
        }
        catch(const std::exception& e)
        {
            std::cerr << e.what() << '\n';
        }

        try
        {
            std::cout << "Expected to not created\n";
            Form form9("Test9", 0, 20);
            std::cout << form9 << std::endl;
        }
        catch (const Form::GradeTooHighException &e)
        {
            std::cout << e.what() << std::endl;
        }
        catch(const std::exception& e)
        {
            std::cerr << e.what() << '\n';
        }

        try
        {
            std::cout << "Expected to not created\n";
            Form form10("Test10", 20, 0);
            std::cout << form10 << std::endl;
        }
        catch (const Form::GradeTooHighException &e)
        {
            std::cout << e.what() << std::endl;
        }
        catch(const std::exception& e)
        {
            std::cerr << e.what() << '\n';
        }
    }

    {
        std::cout << "=====Copy and Copy assignment=====\n";
        Form form1("Test1", 20, 30);
        Bureaucrat p("Tester", 10);
        p.signForm(form1);
        std::cout << form1 << std::endl;
        std::cout << "---------------\n";
        Form form2;
        std::cout << form2 << std::endl;
        std::cout << "----------------\n";
        form2 = form1 ;
        std::cout << form2 << std::endl;
        std::cout << "----------------\n";
        Form form3(form1);
        std::cout << form3 << std::endl;
        std::cout << "----------------\n";
        Form form4("Test4", 20, 50);
        Form form5("Test5", 40, 60);
        Bureaucrat p2("Tester2", 10);
        form4.beSigned(p2);
        std::cout << "befor copy: \n";
        std::cout << form4 << std::endl;
        std::cout << form5 << std::endl;
        form5 = form4;
        std::cout << "After copy and expected to see signed form5: \n";
        std::cout << form4 << std::endl;
        std::cout << form5 << std::endl;
    }
    
    return 0;
}