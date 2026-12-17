#ifndef LF_GAME_HPP
#define LF_GAME_HPP

#include <initializer_list>
#include <iostream>
#include <string>

#include "Field.hpp"
#include "Radar.hpp"
#include "Tower.hpp"
#include "WaveGenerator.hpp"
#include "WaveQueue.hpp"

namespace lf {

class Game {
public:
    Game();
    Game(std::initializer_list<std::string> waves);
    void run();

private:
    void enqueue(const std::string& waveLine);
    void spawnIfNeeded();
    void enemyPhase();
    bool towerPhase();
    void summary();
    bool chooseTarget();
    bool readLine(std::string& line);
    void afterAttack();

    WaveGenerator generator_;
    WaveQueue queue_;
    Field field_;
    Tower tower_;
    Radar radar_;
    int turn_ = 0;
    int sinceWave_ = 0;
    std::istream& in_ = std::cin;
    std::ostream& out_ = std::cout;
};

}

#endif