#ifndef PERSON_H
#define PERSON_H

#include <string>

// Person: a plain data holder for the user's personal details.
// Single Responsibility: represents personal data and derives simple facts
// about it (like age) - nothing else.
class Person {
public:
    Person(std::string name, std::string dob, std::string address, std::string phone);

    const std::string& getName() const;
    const std::string& getDateOfBirth() const;
    const std::string& getAddress() const;
    const std::string& getPhone() const;

    // Calculates age in years from a DD/MM/YYYY date of birth string.
    int calculateAge() const;

private:
    std::string name_;
    std::string dob_;
    std::string address_;
    std::string phone_;
};

#endif // PERSON_H
