#pragma once
#ifndef FORM_HPP
#define FORM_HPP

#include <iostream>
#include "Bureaucrat.hpp"
#include <string>
#include <exception>


class Bureaucrat;

class Form 
{
public:
    Form();
    Form(const Form &other);
    Form &operator=(const Form &other);
    ~Form();
    
    Form(const std::string name, int gradeSigned, int gradeExecute);
    const std::string getName() const;
    bool getIsSigned() const;
    int getGradeSigned() const;
    int getGradeExecute() const;
    void beSigned(const Bureaucrat &person);
    
    class GradeTooHighException : public std::exception
    {
        public:
            virtual const char* what() const throw();
    };
    class GradeTooLowException : public std::exception
    {
        public:
            virtual const char* what() const throw();
    };

private:
    const std::string _name;
    bool _isSigned;
    const int _gradeSigned;
    const int _gradeExecute;
};

std::ostream &operator<<(std::ostream &out, const Form &f);

#endif // FORM_HPP