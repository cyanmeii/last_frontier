#include "Field.hpp"

#include <algorithm>
#include <numeric>
#include <stdexcept>
#include <utility>

#include "Exceptions.hpp"
#include "Functors.hpp"

namespace lf {

std::vector<EnemyPtr> Field::accept(std::vector<UniqueEnemy> wave) {
    std::vector<EnemyPtr> fresh;
    fresh.reserve(wave.size());
    for (UniqueEnemy& item : wave) {
        EnemyPtr shared = std::move(item);
        enemies_.push_back(shared);
        fresh.push_back(std::move(shared));
    }
    return fresh;
}

ArrivalReport Field::advance() {

    std::for_each(enemies_.begin(), enemies_.end(), [](const EnemyPtr& enemy) { enemy->move(); });

    ArrivalReport report;

    for (const EnemyPtr& enemy : enemies_) {

        if (enemy->distanceToTower() <= 0.0) {

            report.damage += enemy->damage();

            report.labels.push_back(enemy->label());
        }
    }

    enemies_.erase(

        std::remove_if(enemies_.begin(), enemies_.end(), [](const EnemyPtr& enemy) { return enemy->distanceToTower() <= 0.0; }),
        enemies_.end());

    return report;
}

void Field::removeDead() {

    enemies_.erase(
        std::remove_if(enemies_.begin(), enemies_.end(), IsDead{}),
        enemies_.end());
}

const EnemyPtr& Field::at(std::size_t number) const {
    try {
        return enemies_.at(number - 1);
    } catch (const std::out_of_range&) {
        throw EnemyNotFound(number);
    }
}

const std::vector<EnemyPtr>& Field::enemies() const { return enemies_; }

bool Field::empty() const { return enemies_.empty(); }

std::size_t Field::size() const { return enemies_.size(); }

std::map<std::string, int> Field::countByName() const {

    std::map<std::string, int> counts;

    for (const EnemyPtr& enemy : enemies_) {
        ++counts[enemy->name()];
    }

    return counts;
}

int Field::totalHealth() const {
    return std::accumulate(enemies_.begin(), enemies_.end(), 0, [](int sum, const EnemyPtr& enemy)
     { return sum + enemy->health(); });
}

}