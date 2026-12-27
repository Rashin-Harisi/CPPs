# CPP Module 05 — Repetition and Exceptions

This module introduces exception handling and combines it with inheritance,
abstract classes, runtime polymorphism, and object creation.

## Main Concepts

### Exception Handling

- `throw`: reports an error by throwing an exception object.
- `try`: surrounds operations that may throw.
- `catch`: handles an exception of a compatible type.
- `std::exception`: provides a common base for custom exceptions.
- `what()`: returns a description of the error.

Catch exceptions by const reference. When using several catch blocks,
place specific exception types before their base types.

Throwing an exception does not automatically undo earlier changes.
Validate conditions before modifying an object's state.

### Constant Members

Constant attributes must be initialized in constructor initialization lists.
They cannot be reassigned in a copy assignment operator.

Members are initialized in their declaration order in the header,
regardless of their order in the initialization list.

### Abstract Classes and Polymorphism

A pure virtual function makes a class abstract:

    virtual void execute(const Bureaucrat &executor) const = 0;

An abstract class cannot be instantiated directly, but pointers and references
to it can refer to concrete child objects.

Calling a virtual function through a base reference or pointer executes
the implementation belonging to the actual object.

A virtual base destructor allows safe deletion through a base pointer.

## ex00 — Bureaucrat

Implemented a bureaucrat with:

- A constant name.
- A grade between 1 and 150.
- Grade increment and decrement methods.
- Custom exceptions for invalid grades.
- An overloaded insertion operator for printing.

Grade 1 is the highest rank; grade 150 is the lowest.

- Incrementing rank decreases the grade number.
- Decrementing rank increases the grade number.
- An invalid change throws before modifying the grade.

Output format:

    John, bureaucrat grade 42.

## ex01 — Form

Implemented a Form with four private attributes:

- Constant name.
- Signed status, initially false.
- Constant grade required for signing.
- Constant grade required for execution.

Both required grades must be between 1 and 150.

`beSigned()` checks the bureaucrat's grade:

- Grade <= required signing grade: mark the form as signed.
- Grade > required signing grade: throw GradeTooLowException.

`Bureaucrat::signForm()` calls `beSigned()` and prints either a success
message or the reason for failure.

Form and Bureaucrat interact through member functions; Form does not
inherit from Bureaucrat.

## ex02 — AForm and Concrete Forms

Converted Form into the abstract base class AForm and added execution.

Before executing a form, check that:

1. The form has been signed.
2. The executor has a sufficient grade.

In this implementation, a protected `checkExecution()` helper centralizes
these checks. Each child calls it before performing its operation.

| Form | Signing grade | Execution grade | Operation |
|---|---:|---:|---|
| ShrubberyCreationForm | 145 | 137 | Writes ASCII trees to `<target>_shrubbery` |
| RobotomyRequestForm | 72 | 45 | Prints drilling noises and reports robotomy success or failure |
| PresidentialPardonForm | 25 | 5 | Announces a pardon by Zaphod Beeblebrox |

Each concrete form receives its target through its constructor.

`Bureaucrat::executeForm()` calls the virtual execution method and reports
whether execution completed or threw an exception.

Important distinctions:

- Missing signature or insufficient rank prevents execution.
- Random robotomy failure is a normal result and prints a message.
- File creation or writing failure throws an exception in this implementation.
- Copying a child copies both its base state and its target.

## ex03 — Intern

Implemented an Intern that creates forms through:

    AForm *makeForm(std::string name, std::string target);

Supported names:

- `shrubbery creation`
- `robotomy request`
- `presidential pardon`

An array of names and an array of pointers to helper member functions
select the appropriate form without a long if/else chain.

Each helper creates a concrete form with `new` and returns it as `AForm*`.

For an unknown name, this implementation prints an error and returns NULL.
The caller must check the pointer before using it.

The caller owns the returned form and must delete it.
The form can outlive the Intern that created it.

## Testing

The tests cover:

- Valid and invalid grades.
- Boundary values: 0, 1, 2, 149, 150, and 151.
- Signing and execution just above, exactly at, and below the required rank.
- Correct exception types.
- Preservation of state after rejected operations.
- Copy construction and copy assignment.
- Polymorphic execution and deletion.
- File creation and file errors.
- Valid and unknown Intern requests.
- Independent form instances and object lifetimes.

PASS/FAIL checks make results visible without manually comparing every output.
Valgrind checks memory leaks and invalid memory operations.

## Makefile Note — Header Dependencies

Header dependencies ensure that changing a header recompiles affected source
files. They are separate from include guards, which prevent repeated inclusion
within a compilation unit.

### Manual Dependencies

    %.o: %.cpp $(HEADER)

Every object depends on every listed header. Any listed header change rebuilds
all objects. New headers must be added to HEADER manually.

### Automatic Dependencies

    DEP = $(MANDATORY_OBJ:.o=.d)

    %.o: %.cpp
        @$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

    -include $(DEP)

The recipe line must begin with a real Tab.

- `-MMD`: generates dependency files for source files and non-system headers.
- `-MP`: adds placeholder header targets to avoid stale-dependency errors
  after a header is removed.
- `-include`: reads dependency files without failing when they do not yet exist.

Only affected objects are rebuilt. Remove generated `.d` files in `clean`,
alongside `.o` files.

After introducing automatic dependencies, run `make re` once so existing
objects are rebuilt with their dependency files.