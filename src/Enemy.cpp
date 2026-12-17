#include "Enemy.hpp"

#include <algorithm>
#include <iomanip>
#include <ostream>
#include <utility>

namespace lf {

int Enemy::nextId_ = 1;

std::string toString(Element element) {
    return element == Element::Lightning ? "electricity" : "fire";
}

Enemy::Enemy(std::string name, double speed, int damage, int maxHealth)
    : id_(nextId_++),
      name_(std::move(name)),
      health_(maxHealth),
      maxHealth_(maxHealth),
      speed_(speed),
      position_(0.0),
      damage_(damage) {}

int Enemy::id() const { return id_; }

const std::string& Enemy::name() const { return name_; }

std::string Enemy::label() const { return name_ + "#" + std::to_string(id_); }

int Enemy::health() const { return health_; }

int Enemy::maxHealth() const { return maxHealth_; }

double Enemy::speed() const { return speed_; }

double Enemy::position() const { return position_; }

int Enemy::damage() const { return damage_; }

double Enemy::distanceToTower() const {
    return std::max(0.0, config::kRoadLength - position_);
}

int Enemy::thirdOfMax() const {
    return std::max(1, maxHealth_ / 3);
}

bool Enemy::isDead() const { 
    return health_ <= 0; 
}

void Enemy::move() { position_ += speed_; }

void Enemy::takeDamage(int amount) {

    if (isDead()) return;

    health_ = std::max(0, health_ - amount);

    if (!isDead()) onWound();
}

void Enemy::kill() { health_ = 0; }

void Enemy::scaleSpeed(double factor) { speed_ *= factor; }

std::ostream& operator<<(std::ostream& os, const Enemy& enemy) {
    os << enemy.label()
       << " [HP " << enemy.health() << '/' << enemy.maxHealth()
       << std::fixed << std::setprecision(1)
       << ", скорость " << enemy.speed()
       << ", до башни " << enemy.distanceToTower() << ']';
    return os;
}

// Гоблин
Goblin::Goblin(double speed, int damage) : Enemy("goblin", speed, damage) {}

bool Goblin::weakTo(Element) const { return false; }

void Goblin::onWound() {}

// Слайм
Slime::Slime(double speed, int damage) : Enemy("slime", speed, damage) {}
bool Slime::weakTo(Element element) const { return element == Element::Lightning; }
void Slime::onWound() { scaleSpeed(0.5); }

// Энт
Ent::Ent(double speed, int damage) : Enemy("ent", speed, damage) {}
bool Ent::weakTo(Element element) const { return element == Element::Fire; }
void Ent::onWound() { scaleSpeed(2.0); }

}