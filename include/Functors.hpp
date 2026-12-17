#ifndef LF_FUNCTORS_HPP
#define LF_FUNCTORS_HPP

#include <set>

#include "Enemy.hpp"

namespace lf {

class InRadius {
public:
    explicit InRadius(double radius) : radius_(radius) {}
    bool operator()(const EnemyPtr& enemy) const {
        return enemy->distanceToTower() <= radius_;
    }
private:
    double radius_;
};

struct IsDead {
    bool operator()(const EnemyPtr& enemy) const {
        return enemy->isDead();
    }
};

class ByElement {
public:
    explicit ByElement(Element element) : element_(element) {}
    bool operator()(const EnemyPtr& enemy) {
        if (!enemy || enemy->isDead()) return false;
        if (!enemy->weakTo(element_)) return false;
        if (weakened_.count(enemy->id()) > 0) {
            enemy->kill();
        } else {
            enemy->takeDamage(enemy->thirdOfMax());
            weakened_.insert(enemy->id());
        }
        return true;
    }
    bool isWeakened(int enemyId) const {
        return weakened_.count(enemyId) > 0;
    }
private:
    Element element_;
    std::set<int> weakened_;
};

struct CloserToTower {
    bool operator()(const EnemyPtr& a, const EnemyPtr& b) const {
        if (a->distanceToTower() != b->distanceToTower())
            return a->distanceToTower() < b->distanceToTower();
        return a->id() < b->id();
    }
};

struct Thicker {
    bool operator()(const EnemyPtr& a, const EnemyPtr& b) const {
        if (a->health() != b->health()) 
            return a->health() > b->health();
        return a->id() < b->id();
    }
};

struct Faster {
    bool operator()(const EnemyPtr& a, const EnemyPtr& b) const {
        if (a->speed() != b->speed())
            return a->speed() > b->speed();
        return a->id() < b->id();
    }
};

}

#endif