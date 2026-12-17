#ifndef LF_WAVE_QUEUE_HPP
#define LF_WAVE_QUEUE_HPP

#include <cstddef>
#include <list>
#include <utility>
#include <vector>

#include "Exceptions.hpp"
#include "Enemy.hpp"

namespace lf {

class WaveQueue {
public:
    void push(std::vector<UniqueEnemy> wave) {
        waves_.push_back(std::move(wave));
    }
    std::vector<UniqueEnemy> pop() {
        if (waves_.empty())
            throw GameException("The queue is empty");
        std::vector<UniqueEnemy> wave = std::move(waves_.front());
        waves_.pop_front();
        return wave;
    }
    bool empty() const { return waves_.empty(); }
    std::size_t size() const { return waves_.size(); }
private:
    std::list<std::vector<UniqueEnemy>> waves_;
};

}

#endif