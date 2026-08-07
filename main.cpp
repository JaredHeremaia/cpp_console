// ============================================================================
// Personal Profile Console App
//
// Collects personal details and personal preferences from the user, prints a
// short "fact" for each preference, and renders a small ASCII bar graph
// summarising the data.
//
// This file only orchestrates the classes defined in the other modules -
// see Person, FactProvider, Preference, GraphRenderer, and InputService.
// ============================================================================

#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include "FactProvider.h"
#include "GraphRenderer.h"
#include "InputService.h"
#include "Person.h"
#include "Preference.h"

namespace {

void printBanner(const std::string& title) {
    std::cout << "\n=== " << title << " ===\n";
}

void printPersonSummary(const Person& person) {
    printBanner("Your Profile");
    std::cout << "Name         : " << person.getName() << "\n";
    std::cout << "Date of Birth: " << person.getDateOfBirth()
              << "  (Age: " << person.calculateAge() << ")\n";
    std::cout << "Address      : " << person.getAddress() << "\n";
    std::cout << "Phone        : " << person.getPhone() << "\n";
}

void printPreferenceFacts(const std::vector<std::unique_ptr<Preference>>& prefs) {
    printBanner("Fun Facts About Your Favourites");
    for (const auto& pref : prefs) {
        // Polymorphic calls - each Preference knows its own label and fact.
        std::cout << pref->getCategoryName() << " (" << pref->getValue() << "):\n"
                  << "  " << pref->getFact() << "\n\n";
    }
}

} // namespace

int main() {
    std::cout << "Welcome! Let's build your personal profile.\n";

    // --- Personal details ---------------------------------------------
    printBanner("Personal Details");
    std::string name    = InputService::readNonEmptyLine("Full name: ");
    std::string dob      = InputService::readDate("Date of birth (DD/MM/YYYY): ");
    std::string address  = InputService::readNonEmptyLine("Address: ");
    std::string phone    = InputService::readNonEmptyLine("Phone number: ");

    Person person(name, dob, address, phone);

    // --- Preferences -----------------------------------------------------
    printBanner("Your Favourites");
    std::string colour  = InputService::readNonEmptyLine("Favourite colour: ");
    std::string country  = InputService::readNonEmptyLine("Favourite country: ");
    std::string animal   = InputService::readNonEmptyLine("Favourite animal: ");

    std::vector<std::unique_ptr<Preference>> preferences;
    preferences.push_back(std::make_unique<ColourPreference>(colour, FactProviderFactory::createColourProvider()));
    preferences.push_back(std::make_unique<CountryPreference>(country, FactProviderFactory::createCountryProvider()));
    preferences.push_back(std::make_unique<AnimalPreference>(animal, FactProviderFactory::createAnimalProvider()));

    // --- Output ----------------------------------------------------------
    printPersonSummary(person);
    printPreferenceFacts(preferences);

    // --- Graph -------------------------------------------------------------
    printBanner("Profile Snapshot (Graph)");
    std::vector<std::pair<std::string, int>> chartData = {
        {"Age",                 person.calculateAge()},
        {"Name length",         static_cast<int>(name.size())},
        {"Address length",      static_cast<int>(address.size())},
        {"Colour name length",  static_cast<int>(colour.size())},
        {"Country name length", static_cast<int>(country.size())},
        {"Animal name length",  static_cast<int>(animal.size())},
    };

    // Programmed against the IGraphRenderer interface, not the concrete class.
    std::unique_ptr<IGraphRenderer> renderer = std::make_unique<BarChartRenderer>();
    renderer->render(chartData);

    std::cout << "\nThanks, " << name << " - that's your full profile above!\n";
    return 0;
}
