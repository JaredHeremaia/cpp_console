#ifndef PREFERENCE_H
#define PREFERENCE_H

#include <memory>
#include <string>

#include "FactProvider.h"

// Preference: abstract base for a single favourite thing (colour, country,
// animal, ...). Depends on the IFactProvider abstraction (injected via the
// constructor) rather than any concrete fact source.
class Preference {
public:
    Preference(std::string value, std::shared_ptr<IFactProvider> provider);
    virtual ~Preference() = default;

    // Each derived class supplies its own display label.
    virtual std::string getCategoryName() const = 0;

    const std::string& getValue() const;
    std::string getFact() const;

protected:
    std::string value_;
    std::shared_ptr<IFactProvider> provider_;
};

class ColourPreference : public Preference {
public:
    using Preference::Preference;
    std::string getCategoryName() const override;
};

class CountryPreference : public Preference {
public:
    using Preference::Preference;
    std::string getCategoryName() const override;
};

class AnimalPreference : public Preference {
public:
    using Preference::Preference;
    std::string getCategoryName() const override;
};

#endif // PREFERENCE_H
