#include "FactProvider.h"
#include "StringUtil.h"

MapFactProvider::MapFactProvider(std::map<std::string, std::string> facts, std::string defaultFactTemplate)
    : facts_(std::move(facts)), defaultFactTemplate_(std::move(defaultFactTemplate)) {}

std::string MapFactProvider::getFact(const std::string& key) const {
    auto it = facts_.find(strutil::toLower(key));
    if (it != facts_.end()) {
        return it->second;
    }
    // Fallback: substitute the value into a generic template.
    std::string fact = defaultFactTemplate_;
    auto pos = fact.find("{}");
    if (pos != std::string::npos) {
        fact.replace(pos, 2, key);
    }
    return fact;
}

std::shared_ptr<IFactProvider> FactProviderFactory::createColourProvider() {
    std::map<std::string, std::string> facts = {
        {"red",    "Red is the first colour visible in a rainbow and the longest wavelength humans can see."},
        {"blue",   "Blue is the world's most popular favourite colour, according to most global surveys."},
        {"green",  "Green is the colour the human eye is most sensitive to."},
        {"yellow", "Yellow is the most visible colour from a distance, which is why taxis and school buses use it."},
        {"purple", "Purple dye was once so expensive that only royalty could afford to wear it."},
        {"black",  "Black isn't a colour on the visible spectrum - it's the absence of reflected light."},
        {"white",  "White light is actually made up of every colour of the visible spectrum combined."},
        {"orange", "Orange the colour was named after the fruit, not the other way around."},
        {"pink",   "Pink was originally considered a masculine colour in parts of early 20th-century culture."},
    };
    return std::make_shared<MapFactProvider>(
        facts, "'{}' is a great choice - every colour carries its own unique story!");
}

std::shared_ptr<IFactProvider> FactProviderFactory::createCountryProvider() {
    std::map<std::string, std::string> facts = {
        {"new zealand", "New Zealand was one of the first countries in the world to grant women the right to vote, in 1893."},
        {"australia",   "Australia is home to more than 80% of species that exist nowhere else on Earth."},
        {"japan",       "Japan has more than 6,800 islands, though only around 430 of them are inhabited."},
        {"canada",      "Canada has the longest coastline of any country in the world."},
        {"brazil",      "Brazil is home to roughly 60% of the Amazon rainforest."},
        {"france",      "France is the most visited country in the world by international tourists."},
        {"india",       "India is the birthplace of four major world religions: Hinduism, Buddhism, Jainism, and Sikhism."},
        {"egypt",       "Egypt's Great Pyramid of Giza was the tallest man-made structure on Earth for over 3,800 years."},
        {"iceland",     "Iceland runs almost entirely on renewable geothermal and hydropower energy."},
    };
    return std::make_shared<MapFactProvider>(
        facts, "'{}' sounds like a fascinating place with a rich history all its own!");
}

std::shared_ptr<IFactProvider> FactProviderFactory::createAnimalProvider() {
    std::map<std::string, std::string> facts = {
        {"dog",      "Dogs' noses are so unique that they can be used like a fingerprint for identification."},
        {"cat",      "Cats spend around 70% of their lives asleep."},
        {"lion",     "A lion's roar can be heard from as far as 8 kilometres away."},
        {"elephant", "Elephants are one of the few animals that can recognise themselves in a mirror."},
        {"dolphin",  "Dolphins have names for each other - unique whistles they use to identify themselves."},
        {"penguin",  "Penguins propose to their mates with a pebble in some species."},
        {"tiger",    "No two tigers have the same stripe pattern - it's as unique as a human fingerprint."},
        {"owl",      "Owls can rotate their heads up to 270 degrees without injury."},
        {"kiwi",     "The kiwi bird lays the largest egg relative to its body size of any bird in the world."},
    };
    return std::make_shared<MapFactProvider>(
        facts, "The '{}' is a wonderful animal - nature always has something interesting in store!");
}
