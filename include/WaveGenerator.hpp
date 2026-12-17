#ifndef LF_WAVE_GENERATOR_HPP
#define LF_WAVE_GENERATOR_HPP

#include <string>
#include <vector>

#include "Enemy.hpp"

namespace lf {

class WaveGenerator {
public:
    std::vector<UniqueEnemy> generate(const std::string& waveLine) const;

    static std::vector<std::string> defaultWaves();
};

}

#endif