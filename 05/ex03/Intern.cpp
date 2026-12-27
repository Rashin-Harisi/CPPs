#include "Intern.hpp"

Intern::Intern()
{
}

Intern::Intern(const Intern &other)
{
    (void)other;
}

Intern &Intern::operator=(const Intern &other)
{
    if (this != &other)
    {
    }
    return *this;
}

Intern::~Intern()
{
}

AForm *Intern::makeForm(std::string name_form, std::string target_name)
{
    std::string forms[3] = {"shrubbery creation", "robotomy request", "presidential pardon"};
    AForm *(Intern::*actions[3])(std::string) = {
        &Intern::creatShrubbery,
        &Intern::createRobotomy,
        &Intern::createPresidential
    };
    for (int i= 0; i < 3; i++)
    {
        if( name_form == forms[i])
        {
            AForm *form = (this->*actions[i])(target_name);
            std::cout << "Intern creates " << name_form << std::endl;
            return form;
        }
    }
    std::cerr << "Unknown form: " << name_form << std::endl;
    return NULL;
}


AForm *Intern::creatShrubbery(std::string target)
{
    AForm *form =  new ShrubberyCreationForm(target);
    return form;
}

AForm *Intern::createRobotomy(std::string target)
{
    AForm *form = new RobotomyRequestForm(target);
    return form;
}

AForm *Intern::createPresidential(std::string target)
{
    AForm *form = new PresidentialPardonForm(target);
    return form;
}
