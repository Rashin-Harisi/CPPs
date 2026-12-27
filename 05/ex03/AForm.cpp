#include "AForm.hpp"
#include "Bureaucrat.hpp"

AForm::AForm(): _name("Default"), _isSigned(false),
    _gradeSigned(150), _gradeExecute(150)
{}

AForm::AForm(const std::string name, int gradeSigned, int gradeExecute):
     _name(name), _isSigned(false), _gradeSigned(gradeSigned), _gradeExecute(gradeExecute) 
{
    if (gradeExecute < 1 || gradeSigned < 1)
        throw GradeTooHighException();
    if (gradeExecute > 150 || gradeSigned > 150)
        throw GradeTooLowException();
}

AForm::AForm(const AForm &other) :
    _name(other._name), _isSigned(other._isSigned), _gradeSigned(other._gradeSigned), _gradeExecute(other._gradeExecute)
{}

AForm &AForm::operator=(const AForm &other)
{
    if (this != &other)
    {
        this->_isSigned = other._isSigned;
    }
    return *this;
}

AForm::~AForm()
{}

std::string AForm::getName() const
{
    return _name;
}
bool AForm::getIsSigned() const
{
    return _isSigned;
}
int AForm::getGradeSigned() const
{
    return _gradeSigned;
}
int AForm::getGradeExecute() const
{
    return _gradeExecute;
}
void AForm::beSigned(const Bureaucrat &person)
{
    if (person.getGrade() <= this->_gradeSigned)
        this->_isSigned = true;
    else
        throw GradeTooLowException();
}


const char *AForm::GradeTooHighException::what() const throw()
{
    return ("Grade is too high!");
}

const char *AForm::GradeTooLowException::what() const throw()
{
    return ("Grade is too low!");
}
const char *AForm::FormIsNotSigned::what() const throw()
{
    return ("Form is not signed!");
}

std::ostream &operator<<(std::ostream &out, const AForm &f)
{
    out << "Form InFormation: \n";
    out << "Name: " << f.getName() << "\n";
    out << "Sigend: " << f.getIsSigned() << "\n";
    out << "Grade Signe: " << f.getGradeSigned() << "\n";
    out << "Grade Execute: " << f.getGradeExecute() << "\n";
    return out;
}

void AForm::checkExecution(const Bureaucrat &executor) const
{
    if (this->_isSigned == false)
        throw FormIsNotSigned();
    if (executor.getGrade() > this->_gradeExecute)
        throw GradeTooLowException();
}
