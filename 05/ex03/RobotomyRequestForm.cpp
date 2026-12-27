#include "RobotomyRequestForm.hpp"
#include <cstdlib>

RobotomyRequestForm::RobotomyRequestForm()
{
}

RobotomyRequestForm::RobotomyRequestForm(std::string target): AForm(target, 72, 45)
{
    _target = target;
}

RobotomyRequestForm::RobotomyRequestForm(const RobotomyRequestForm &other): AForm(other), _target(other._target)
{
}

RobotomyRequestForm &RobotomyRequestForm::operator=(const RobotomyRequestForm &other)
{
    if (this != &other)
    {
        AForm::operator=(other);
        _target = other._target;
    }
    return *this;
}

RobotomyRequestForm::~RobotomyRequestForm()
{
}

void RobotomyRequestForm::execute(Bureaucrat const &executor)const
{
    checkExecution(executor);
    std::cout << "Bzzzzzzz..........drilling noise........\n";
    int randNumber = rand() % 2; //generate randomlly number between 0 and 1
    if (randNumber == 1)
        std::cout << _target << " has been robotomized successfully.\n";
    else
        std::cout << "The robotomy failed!\n";
}


