#ifndef INPUT_SERVICE_H
#define INPUT_SERVICE_H

#include <string>

// InputService: responsible only for reading and lightly validating console
// input, kept separate from business logic (Single Responsibility Principle).
class InputService {
public:
    static std::string readNonEmptyLine(const std::string& prompt);

    // Accepts a date in DD/MM/YYYY format with basic range checking.
    static std::string readDate(const std::string& prompt);
};

#endif // INPUT_SERVICE_H
