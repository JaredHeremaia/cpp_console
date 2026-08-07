#ifndef FACT_PROVIDER_H
#define FACT_PROVIDER_H

#include <map>
#include <memory>
#include <string>

// IFactProvider: abstraction for "give me a fact about this value".
// Preference classes depend on this interface, not on a concrete data
// source (Dependency Inversion Principle).
class IFactProvider {
public:
    virtual ~IFactProvider() = default;
    virtual std::string getFact(const std::string& key) const = 0;
};

// Concrete provider backed by an in-memory lookup table, with a graceful
// fallback for values it doesn't recognise.
class MapFactProvider : public IFactProvider {
public:
    MapFactProvider(std::map<std::string, std::string> facts, std::string defaultFactTemplate);

    std::string getFact(const std::string& key) const override;

private:
    std::map<std::string, std::string> facts_;
    std::string defaultFactTemplate_;
};

// FactProviderFactory: builds the fact providers for each category.
// Adding a new category only means adding a new factory method here -
// nothing else in the codebase needs to change (Open/Closed Principle).
class FactProviderFactory {
public:
    static std::shared_ptr<IFactProvider> createColourProvider();
    static std::shared_ptr<IFactProvider> createCountryProvider();
    static std::shared_ptr<IFactProvider> createAnimalProvider();
};

#endif // FACT_PROVIDER_H
