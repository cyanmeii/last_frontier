#include "WaveGenerator.hpp"

#include <cmath>
#include <memory>
#include <stdexcept>

#include "Exceptions.hpp"

namespace lf {

namespace {

bool endsWith(const std::string& text, const std::string& suffix) {
    return text.size() >= suffix.size()
        && text.compare(text.size() - suffix.size(), suffix.size(), suffix) == 0;
}

double parseValue(const std::string& part, const std::string& suffix, const std::string& what) {
    if (!endsWith(part, suffix))
        throw WaveParseError(what + " must end with '" + suffix + "', but there is '" + part + "'");
    const std::string digits = part.substr(0, part.size() - suffix.size());
    try {
        std::size_t used = 0;
        const double value = std::stod(digits, &used);
        if (used != digits.size() || !std::isfinite(value))
            throw WaveParseError(what + ": invalid number '" + digits + "'");
        return value;
    } catch (const std::logic_error&) {
        throw WaveParseError(what + ": '" + digits + "' is not a number");
    }
}

UniqueEnemy makeEnemy(const std::string& name, double speed, int damage) {
    if (name == "goblin") return std::make_unique<Goblin>(speed, damage);
    if (name == "slime")  return std::make_unique<Slime>(speed, damage);
    if (name == "ent")    return std::make_unique<Ent>(speed, damage);
    throw WaveParseError("Unknown enemy type '" + name + "'");
}

}

std::vector<UniqueEnemy> WaveGenerator::generate(const std::string& waveLine) const {
    std::vector<UniqueEnemy> wave;
    std::size_t start = 0;
    while (start <= waveLine.size()) {
        std::size_t end = waveLine.find(';', start);
        if (end == std::string::npos) end = waveLine.size();
        const std::string entry = waveLine.substr(start, end - start);
        start = end + 1;
        if (entry.empty()) continue;

        const std::size_t firstColon = entry.find(':');
        if (firstColon == std::string::npos)
            throw WaveParseError("in entry '" + entry + "' not ':'");
        const std::size_t secondColon = entry.find(':', firstColon + 1);
        if (secondColon == std::string::npos)
            throw WaveParseError("in entry '" + entry + "': there is no damage");

        const std::string name     = entry.substr(0, firstColon);
        const std::string speedStr = entry.substr(firstColon + 1, secondColon - firstColon - 1);
        const std::string dmgStr   = entry.substr(secondColon + 1);

        const double speed = parseValue(speedStr, "spd", "speed");
        const double dmg   = parseValue(dmgStr, "dmg", "damage");
        if (speed <= 0.0)
            throw WaveParseError("Speed must be positive in entry '" + entry + "'");
        if (dmg < 0.0 || dmg != std::floor(dmg))
            throw WaveParseError("Damage must be integer in entry '" + entry + "'");

        wave.push_back(makeEnemy(name, speed, static_cast<int>(dmg)));
    }

    return wave;
}

std::vector<std::string> WaveGenerator::defaultWaves() {
    return {
        "goblin:1spd:1dmg;goblin:1spd:1dmg",
        "slime:2spd:2dmg;goblin:2spd:1dmg;ent:1spd:3dmg",
        "slime:2spd:2dmg;goblin:4spd:1dmg;ent:1spd:8dmg"
    };
}

}