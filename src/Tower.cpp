// Tower.cpp -- реализация башни
#include "Tower.hpp"                           // собственный заголовок

#include <algorithm>                           // std::sort, std::find_if, std::count_if, std::max
#include <functional>                          // std::ref

namespace lf {                                 // пространство имён проекта

Tower::Tower(int health) : health_(health), maxHealth_(health) {}   // стартовое здоровье = максимум

int Tower::health() const { return health_; }                       // геттер здоровья
int Tower::maxHealth() const { return maxHealth_; }                 // геттер максимума
bool Tower::isDestroyed() const { return health_ <= 0; }            // пала, когда здоровья не осталось
void Tower::takeDamage(int amount) { health_ = std::max(0, health_ - amount); }  // не уходим ниже нуля

EnemyPtr Tower::proposeTarget(const std::vector<EnemyPtr>& candidates, Strategy strategy) const {
    std::vector<EnemyPtr> sorted = candidates;                      // КОПИЯ списка: исходный порядок поля трогать нельзя
    switch (strategy) {                                             // выбираем функтор-компаратор по стратегии
        case Strategy::Closest:  std::sort(sorted.begin(), sorted.end(), CloserToTower{}); break;  // ближайший к башне первым
        case Strategy::Thickest: std::sort(sorted.begin(), sorted.end(), Thicker{});       break;  // самый здоровый первым
        case Strategy::Fastest:  std::sort(sorted.begin(), sorted.end(), Faster{});        break;  // самый быстрый первым
    }
    return sorted.empty() ? nullptr : sorted.front();               // цель -- первый элемент результата (или пусто)
}

void Tower::setTarget(EnemyPtr target) { target_ = std::move(target); }   // забираем указатель в поле башни
const EnemyPtr& Tower::target() const { return target_; }                 // отдаём текущую цель

void Tower::validateTarget() {
    if (target_ && (target_->isDead() || target_->distanceToTower() <= 0.0))  // цель мертва или уже у башни?
        target_.reset();                                            // отпускаем ссылку, иначе мёртвый враг не будет удалён из памяти
}

bool Tower::pointStrike() {
    if (!target_) return false;                                     // цели нет -- стрелять не в кого
    target_->kill();                                                // гарантированное уничтожение
    return true;                                                    // выстрел состоялся
}

std::size_t Tower::elementStrike(Element element, const std::vector<EnemyPtr>& enemies) {
    ByElement& functor = (element == Element::Lightning) ? lightning_ : fire_;  // ссылка на нужный функтор башни
    // std::ref ВАЖЕН: алгоритмы принимают предикат ПО ЗНАЧЕНИЮ (копируют). Без ref копия
    // ослабила бы врагов, а набор ослабленных в нашем функторе остался бы пустым.
    const auto hit = std::count_if(enemies.begin(), enemies.end(), std::ref(functor));  // считаем и обрабатываем одним проходом
    return static_cast<std::size_t>(hit);                           // count_if возвращает знаковый тип -- приводим к size_t
}

std::size_t Tower::zoneStrike(const std::vector<EnemyPtr>& enemies) {
    const InRadius inZone(config::kZoneRadius);                     // функтор «В радиусе» с радиусом 4
    std::size_t hits = 0;                                           // счётчик задетых
    auto it = enemies.begin();                                      // итератор -- "закладка" на текущую позицию
    while ((it = std::find_if(it, enemies.end(), inZone)) != enemies.end()) {  // ищем следующего в радиусе
        if (!(*it)->isDead()) {                                     // мёртвых не добиваем повторно
            (*it)->takeDamage((*it)->thirdOfMax());                 // зона отнимает треть максимального здоровья
            ++hits;                                                 // ещё один задет
        }
        ++it;                                                       // двигаем "закладку" за найденного, иначе зациклимся
    }
    return hits;                                                    // сколько задето
}

bool Tower::isWeakened(int enemyId) const {
    return lightning_.isWeakened(enemyId) || fire_.isWeakened(enemyId);   // ослаблен хоть одной стихией
}

}                                              // конец namespace lf
