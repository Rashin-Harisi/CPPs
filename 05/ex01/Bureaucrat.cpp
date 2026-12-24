#include "Bureaucrat.hpp"

Bureaucrat::Bureaucrat(std::string name, int grade): _name(name)
{
    if (grade < 1)
        throw GradeTooHighException();
    // we need to create an instance of class GradeTooHeighException, and just throw it
    // throw does not print anything itself, just passes the error, if there is no fit catch for that error
    // the program will be terminated.
    else if (grade > 150)
        throw GradeTooLowException();
    else
        _grade = grade;

}

Bureaucrat::Bureaucrat(const Bureaucrat &other) : _name(other._name), _grade(other._grade)
{
}

Bureaucrat &Bureaucrat::operator=(const Bureaucrat &other)
{
    if (this != &other)
    {
        // _name is const type, so it cannot be changed in copy assignment.
        this->_grade = other._grade;
    }
    return *this;
}

Bureaucrat::~Bureaucrat()
{
}

std::string Bureaucrat::getName()const
{
    return (_name);
}

int Bureaucrat::getGrade()const
{
    return (_grade);
}

void Bureaucrat::increment()
{
    if (_grade <= 1)
        throw GradeTooHighException();
    _grade--;
    //if (_grade-- < 1) or if (--_grade < 1) are not the corret way to check
    // because the first one compare prevoious value for if statement check
    // then really decrese the grade value
    // in the second one, it throws error and remain grade in an invalid value
    // take _grade = 1 , to undrestand them correctly
}

void Bureaucrat::decrement()
{
    if (_grade >= 150)
        throw GradeTooLowException();
    _grade++;
}

//nested classes' function members
const char *Bureaucrat::GradeTooHighException::what() const throw()
{
    return ("Grade is too high!");
}

const char *Bureaucrat::GradeTooLowException::what() const throw()
{
    return ("Grade is too low!");
}

std::ostream &operator<<(std::ostream &out, const Bureaucrat &p)
{
    out << p.getName() << ", bureaucrat grade "
        << p.getGrade() << ".";
    return out;
}

void Bureaucrat::signForm(Form &form) const
{
    try
    {
        form.beSigned(*this);
        std::cout << this->getName() << " signed " << form.getName() << std::endl;
    }
    catch(const std::exception& e)
    {
        std::cout << this->getName() << " couldn't sign " << form.getName() << " because " << e.what() << std::endl;
    }  
}