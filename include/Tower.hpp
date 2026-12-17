#ifndef LF_TOWER_HPP
#define LF_TOWER_HPP

#include <cstddef>
#include <vector>

#include "Config.hpp"
#include "Enemy.hpp"
#include "Functors.hpp"

namespace lf {

enum class Strategy { Closest, Thickest, Fastest };

class Tower {
public:
    explicit Tower(int health = config::kTowerHealth);

    int health() const;
    int maxHealth() const;
    bool isDestroyed() const;
    void takeDamage(int amount); 

    EnemyPtr proposeTarget(const std::vector<EnemyPtr>& candidates, Strategy strategy) const;

    void setTarget(EnemyPtr target);
    const EnemyPtr& target() const;
    void validateTarget();

    bool pointStrike();
    std::size_t elementStrike(Element element, const std::vector<EnemyPtr>& enemies);
    std::size_t zoneStrike(const std::vector<EnemyPtr>& enemies);

    bool isWeakened(int enemyId) const;

private:
    int health_;
    int maxHealth_;
    EnemyPtr target_;
    ByElement lightning_{Element::Lightning};
    ByElement fire_{Element::Fire};
};

}

#endif