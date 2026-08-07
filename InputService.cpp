#include "InputService.h"

#include <iostream>
#include <sstream>

std::string InputService::readNonEmptyLine(const std::string& prompt) {
    std::string line;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, line);
        if (!line.empty()) return line;
        std::cout << "  (this can't be empty - please try again)\n";
    }
}

std::string InputService::readDate(const std::string& prompt) {
    while (true) {
        std::string line = readNonEmptyLine(prompt);
        int day = 0, month = 0, year = 0;
        char sep1 = 0, sep2 = 0;
        std::istringstream iss(line);
        iss >> day >> sep1 >> month >> sep2 >> year;

        bool ok = !iss.fail() && sep1 == '/' && sep2 == '/' &&
                  day >= 1 && day <= 31 && month >= 1 && month <= 12 &&
                  year >= 1900 && year <= 2100;

        if (ok) return line;
        std::cout << "  Please enter a valid date as DD/MM/YYYY (e.g. 05/03/1994).\n";
    }
}
