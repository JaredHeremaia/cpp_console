#include "Person.h"

#include <algorithm>
#include <ctime>
#include <sstream>

Person::Person(std::string name, std::string dob, std::string address, std::string phone)
    : name_(std::move(name)), dob_(std::move(dob)),
      address_(std::move(address)), phone_(std::move(phone)) {}

const std::string& Person::getName() const { return name_; }
const std::string& Person::getDateOfBirth() const { return dob_; }
const std::string& Person::getAddress() const { return address_; }
const std::string& Person::getPhone() const { return phone_; }

int Person::calculateAge() const {
    int day = 0, month = 0, year = 0;
    char sep1 = 0, sep2 = 0;
    std::istringstream iss(dob_);
    iss >> day >> sep1 >> month >> sep2 >> year;

    std::time_t t = std::time(nullptr);
    std::tm* now = std::localtime(&t);
    int curYear = now->tm_year + 1900;
    int curMonth = now->tm_mon + 1;
    int curDay = now->tm_mday;

    int age = curYear - year;
    if (curMonth < month || (curMonth == month && curDay < day)) {
        age--;
    }
    return std::max(age, 0);
}
