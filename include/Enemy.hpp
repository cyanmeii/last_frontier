#ifndef LF_ENEMY_HPP
#define LF_ENEMY_HPP

#include <iosfwd>
#include <memory>
#include <string>

#include "Config.hpp"

namespace lf {

enum class Element { Lightning, Fire };

std::string toString(Element element);

class Enemy {
public:
    Enemy(std::string name, double speed, int damage,
          int maxHealth = config::kEnemyHealth);
    virtual ~Enemy() = default;
    Enemy(const Enemy&) = delete;
    Enemy& operator=(const Enemy&) = delete;

    int id() const;
    const std::string& name() const;
    std::string label() const;
    int health() const;
    int maxHealth() const;
    double speed() const;
    double position() const;
    int damage() const;
    double distanceToTower() const;
    int thirdOfMax() const;
    bool isDead() const;

    void move();
    void takeDamage(int amount);
    void kill();

    virtual bool weakTo(Element element) const = 0;

protected:
    virtual void onWound() = 0;
    void scaleSpeed(double factor);

private:
    static int nextId_;
    int id_;
    std::string name_;
    int health_;
    int maxHealth_;
    double speed_;
    double position_;
    int damage_;
};

std::ostream& operator<<(std::ostream& os, const Enemy& enemy);

using UniqueEnemy = std::unique_ptr<Enemy>;
using EnemyPtr    = std::shared_ptr<Enemy>;

// Гоблин: стихий не боится, ранение скорость не меняет
class Goblin : public Enemy {
public:
    Goblin(double speed, int damage);
    bool weakTo(Element element) const override; 
protected:
    void onWound() override;
};

// Слайм: водоплавающий, боится молнии; от любого попадания вязнет (скорость / 2)
class Slime : public Enemy {
public:
    Slime(double speed, int damage);
    bool weakTo(Element element) const override;
protected:
    void onWound() override;
};

// Энт: древесный, боится огня; от ранения ускоряется (скорость * 2)
class Ent : public Enemy {
public:
    Ent(double speed, int damage);
    bool weakTo(Element element) const override;
protected:
    void onWound() override;
};

}

#endif