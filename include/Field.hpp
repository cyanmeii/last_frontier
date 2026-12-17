#ifndef LF_FIELD_HPP
#define LF_FIELD_HPP

#include <cstddef>
#include <map>
#include <string>
#include <vector>

#include "Enemy.hpp"

namespace lf {

struct ArrivalReport {
    int damage = 0;
    std::vector<std::string> labels;
};

class Field {
public:

    std::vector<EnemyPtr> accept(std::vector<UniqueEnemy> wave);

    ArrivalReport advance();
    void removeDead();

    const EnemyPtr& at(std::size_t number) const;
    const std::vector<EnemyPtr>& enemies() const;

    bool empty() const;
    std::size_t size() const;
    std::map<std::string, int> countByName() const;
    int totalHealth() const;

private:
    std::vector<EnemyPtr> enemies_;
};

}

#endif