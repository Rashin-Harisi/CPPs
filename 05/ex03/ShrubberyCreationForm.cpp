#include "ShrubberyCreationForm.hpp"
#include <fstream>
#include <stdexcept>

ShrubberyCreationForm::ShrubberyCreationForm()
{
}

ShrubberyCreationForm::ShrubberyCreationForm(std::string target) : AForm(target, 145, 137)
{
    _target = target;
}

ShrubberyCreationForm::ShrubberyCreationForm(const ShrubberyCreationForm &other) : AForm(other), _target(other._target)
{
}

ShrubberyCreationForm &ShrubberyCreationForm::operator=(const ShrubberyCreationForm &other)
{
    if (this != &other)
    {
        AForm::operator=(other);
        _target = other._target;
    }
    return *this;
}

ShrubberyCreationForm::~ShrubberyCreationForm()
{
}

void ShrubberyCreationForm::execute(Bureaucrat const &executor) const
{
    checkExecution(executor);
    std::ofstream file;
    std::string fileName = _target + "_shrubbery";
    file.open(fileName.c_str());
    if (!file.is_open())
        throw std::runtime_error("Couldn't creat shruberry file!");
    file << "    *        *    \n"
         << "   ***      ***   \n"
         << "  *****    *****  \n"
         << " *******  ******* \n"
         << "    |        |    \n"
         << "    |        |    \n";
    file.close();
    if (!file)
        throw std::runtime_error("Could not write or close shrubbery file");
}
