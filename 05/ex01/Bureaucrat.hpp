#pragma once
#ifndef BUREAUCRAT_HPP
#define BUREAUCRAT_HPP

#include <iostream>
#include <string>
#include <exception>
#include "Form.hpp"

class Form;

class Bureaucrat
{
public:
    Bureaucrat(std::string name, int grade);
    Bureaucrat(const Bureaucrat &other);
    Bureaucrat &operator=(const Bureaucrat &other);
    ~Bureaucrat();
    std::string getName()const;
    int getGrade()const;
    void increment();
    void decrement();
    void signForm(Form &form) const;
    class GradeTooHighException : public std::exception
    {
        public:
            virtual const char* what() const throw();

    };
    class GradeTooLowException : public std::exception
    {
        public:
            virtual const char* what() const throw();
            // throw => means that this function does not throw any error
            // what => when an error is recieved, provides the message for caller
    };

private:
    const std::string _name;
    int _grade;
    
};

std::ostream &operator<<(std::ostream &out, const Bureaucrat &p);

#endif // BUREAUCRAT_HPP


//when i wnat to use GradeTooHeighException function outside of the 
// Bureaucrat class it would be like : Bureaucrat::GradeTooHeighException
// it's called nested classes
// nested class has access to the enclosing class's private members
// but enclosing class has no special access to members of nested calss

//Base class for std::exception in c++98
/*
class exception {
public:
  exception () throw();
  exception (const exception&) throw();
  exception& operator= (const exception&) throw();
  virtual ~exception() throw();
  virtual const char* what() const throw();
}
  https://cplusplus.com/reference/exception/exception/ 
*/