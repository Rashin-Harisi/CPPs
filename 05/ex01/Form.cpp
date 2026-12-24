#include "Form.hpp"

Form::Form(): _name("Default"), _isSigned(false),
    _gradeSigned(150), _gradeExecute(150)
{}

Form::Form(const std::string name, int gradeSigned, int gradeExecute):
     _name(name), _isSigned(false), _gradeSigned(gradeSigned), _gradeExecute(gradeExecute) 
{
    if (gradeExecute < 1 || gradeSigned < 1)
        throw GradeTooHighException();
    if (gradeExecute > 150 || gradeSigned > 150)
        throw GradeTooLowException();
}

Form::Form(const Form &other) :
    _name(other._name), _isSigned(other._isSigned), _gradeSigned(other._gradeSigned), _gradeExecute(other._gradeExecute)
{}

Form &Form::operator=(const Form &other)
{
    if (this != &other)
    {
        this->_isSigned = other._isSigned;
    }
    return *this;
}

Form::~Form()
{}

const std::string Form::getName() const
{
    return _name;
}
bool Form::getIsSigned() const
{
    return _isSigned;
}
int Form::getGradeSigned() const
{
    return _gradeSigned;
}
int Form::getGradeExecute() const
{
    return _gradeExecute;
}
void Form::beSigned(const Bureaucrat &person)
{
    if (person.getGrade() <= this->_gradeSigned)
        this->_isSigned = true;
    else
        throw GradeTooLowException();
}


const char *Form::GradeTooHighException::what() const throw()
{
    return ("Grade is too high!");
}

const char *Form::GradeTooLowException::what() const throw()
{
    return ("Grade is too low!");
}

std::ostream &operator<<(std::ostream &out, const Form &f)
{
    out << "Form Information: \n";
    out << "Name: " << f.getName() << "\n";
    out << "Sigend: " << f.getIsSigned() << "\n";
    out << "Grade Signe: " << f.getGradeSigned() << "\n";
    out << "Grade Execute: " << f.getGradeExecute() << "\n";
    return out;
}