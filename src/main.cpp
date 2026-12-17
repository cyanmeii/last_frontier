#include <exception>
#include <iostream>

#include "Game.hpp"

int main() {
    try {
        //lf::Game game;
        // Свой уровень:
        lf::Game game{"slime:2spd:2dmg;goblin:4spd:1dmg;ent:1spd:8dmg","goblin:1spd:1dmg"};
        game.run();
    } 
    catch (const std::exception& e) {
        std::cerr << "ERROR: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
