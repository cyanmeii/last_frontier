#include "Radar.hpp"

#include <algorithm>
#include <iomanip> 
#include <ostream>

#include "Config.hpp"
#include "Functors.hpp"

namespace lf {

void Radar::track(const EnemyPtr& enemy) {
    tracks_.push_back(Track{std::weak_ptr<Enemy>(enemy), enemy->label()});
}

void Radar::prune() {
    tracks_.erase(
        std::remove_if(tracks_.begin(), tracks_.end(),
                       [](const Track& t) { return t.ref.expired(); }),
        tracks_.end());
}

void Radar::report(std::ostream& os) {

    prune();

    std::vector<EnemyPtr> alive;

    for (const Track& t : tracks_) {
        if (EnemyPtr enemy = t.ref.lock())
            alive.push_back(std::move(enemy));
    }

    std::sort(alive.begin(), alive.end(), CloserToTower{});

    os << "Radar: ";
    if (alive.empty()) { os << "clear\n"; return; }
    os << alive.size() << " targets\n";

    const InRadius inZone(config::kZoneRadius);
    os << std::fixed << std::setprecision(1);

    for (const EnemyPtr& enemy : alive) {
        os << "  " << enemy->label() << " — before tower: " << enemy->distanceToTower() << " ";
        if (inZone(enemy)) os << "  [IN ZONE]";
        os << '\n';
    }
}

void Radar::announceLost(std::ostream& os) {
    for (const Track& t : tracks_)
        if (t.ref.expired())
            os << "Radar: target lost — " << t.label << '\n';
    prune();
}

}