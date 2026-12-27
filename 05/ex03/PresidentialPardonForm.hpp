#pragma once
#ifndef PRESIDENRIALPARDONFORM_HPP
#define PRESIDENRIALPARDONFORM_HPP

#include <iostream>
#include "AForm.hpp"
#include <string>


class PresidentialPardonForm : public AForm
{
public:
    PresidentialPardonForm();
    PresidentialPardonForm(std::string target);
    PresidentialPardonForm(const PresidentialPardonForm &other);
    PresidentialPardonForm &operator=(const PresidentialPardonForm &other);
    ~PresidentialPardonForm();
    void execute(Bureaucrat const &executor)const;

private:
    std::string _target;
};

#endif 