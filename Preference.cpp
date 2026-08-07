#include "Preference.h"

Preference::Preference(std::string value, std::shared_ptr<IFactProvider> provider)
    : value_(std::move(value)), provider_(std::move(provider)) {}

const std::string& Preference::getValue() const { return value_; }

std::string Preference::getFact() const { return provider_->getFact(value_); }

std::string ColourPreference::getCategoryName() const { return "Favourite Colour"; }
std::string CountryPreference::getCategoryName() const { return "Favourite Country"; }
std::string AnimalPreference::getCategoryName() const { return "Favourite Animal"; }
