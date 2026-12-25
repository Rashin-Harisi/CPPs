#pragma once
#ifndef AFORM_HPP
#define AFORM_HPP

#include <iostream>
#include <string>
#include <exception>


class Bureaucrat;

class AForm 
{
public:
    AForm();
    AForm(const AForm &other);
    AForm &operator=(const AForm &other);
    virtual ~AForm();
    
    AForm(const std::string name, int gradeSigned, int gradeExecute);
    std::string getName() const;
    bool getIsSigned() const;
    int getGradeSigned() const;
    int getGradeExecute() const;
    void beSigned(const Bureaucrat &person);
    virtual void execute(Bureaucrat const &executor)const = 0;
    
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
    class FormIsNotSigned : public std::exception
    {
        public:
            virtual const char* what() const throw();
    };

protected:
    void checkExecution(const Bureaucrat &executor) const;

private:
    const std::string _name;
    bool _isSigned;
    const int _gradeSigned;
    const int _gradeExecute;
};

std::ostream &operator<<(std::ostream &out, const AForm &f);

#endif