#include "Game.hpp"

#include <iomanip>
#include <stdexcept>
#include <utility>

#include "Config.hpp"
#include "Exceptions.hpp"

namespace lf {

Game::Game() {
    for (const std::string& line : WaveGenerator::defaultWaves())
        enqueue(line);
}

Game::Game(std::initializer_list<std::string> waves) {
    for (const std::string& line : waves)
        enqueue(line);
}

void Game::enqueue(const std::string& waveLine) {
    queue_.push(generator_.generate(waveLine));
}

bool Game::readLine(std::string& line) {
    if (!std::getline(in_, line)) return false;
    if (!line.empty() && line.back() == '\r') line.pop_back();
    return true;
}

void Game::run() {
    out_ << "=== LAST FRONTIER ===\n"
         << "The Kingdon had fallen. Only one tower remains. Survive! There are:"
         << queue_.size() << " waves left.\n";
    while (true) {
        ++turn_;
        out_ << "\n######## GAME TURN " << turn_ << " ########\n";
        spawnIfNeeded();
        enemyPhase();
        if (tower_.isDestroyed()) {
            out_ << "\nTower falled. Game over.\n";
            return;
        }
        if (!towerPhase()) {
            out_ << "\nInput is over — game over.\n";
            return;
        }
        summary();
        if (queue_.empty() && field_.empty()) {
            out_ << "\nAll enemy waves was defeated. VICTORY!\n";
            return;
        }
    }
}

void Game::spawnIfNeeded() {
    if (queue_.empty()) return;
    if (!field_.empty() && sinceWave_ < config::kWaveInterval) {
        ++sinceWave_;
        return;
    }
    std::vector<EnemyPtr> fresh = field_.accept(queue_.pop());
    for (const EnemyPtr& enemy : fresh)
        radar_.track(enemy);
    sinceWave_ = 0;
    out_ << "On battlefield appeard " << fresh.size() << " enemies. Remains: "
         << queue_.size() << ".\n";
}

void Game::enemyPhase() {
    out_ << "-- Step 1: enemy phase --\n";
    const ArrivalReport report = field_.advance();
    for (const std::string& label : report.labels)
        out_ << label << " добрался до башни!\n";
    if (report.damage > 0) {
        tower_.takeDamage(report.damage);
        out_ << "Башня получила " << report.damage << " урона. Здоровье башни: "
             << tower_.health() << '/' << tower_.maxHealth() << ".\n";
    }
    tower_.validateTarget();
    radar_.prune();
    radar_.report(out_);
}

bool Game::chooseTarget() {
    std::string line;
    out_ << "Battle strategy: 1 — the closest to tower, 2 — the thickest, 3 — the fastest [1]: ";
    if (!readLine(line)) return false;
    Strategy strategy = Strategy::Closest;
    if (line == "2") strategy = Strategy::Thickest;
    else if (line == "3") strategy = Strategy::Fastest;

    EnemyPtr proposed = tower_.proposeTarget(field_.enemies(), strategy);
    while (true) {

        out_ << "Proposed a target: " << *proposed << "\nEnter — accept, or choose another one more time: ";

        if (!readLine(line)) return false;
        if (line.empty()) break;

        try {
            const long long number = std::stoll(line);
            proposed = field_.at(number < 1 ? 0 : static_cast<std::size_t>(number));
            break;
        } catch (const EnemyNotFound& e) {
            out_ << "ERROR: " << e.what() << ".\n";
        } catch (const std::logic_error&) {
            out_ << "ERROR: input correct numbers only.\n";
        }
    }

    tower_.setTarget(proposed);
    out_ << "The target is detected: " << proposed->label() << ".\n";
    return true;
}

void Game::afterAttack() {
    tower_.validateTarget();
    field_.removeDead();
    radar_.announceLost(out_);
}

bool Game::towerPhase() {
    out_ << "-- STEP 2: tower phase --\n";
    if (field_.empty()) {
        out_ << "No targets, waiting for the next wave.\n";
        return true;
    }
    out_ << "Enemies ahead:\n";
    for (std::size_t i = 1; i <= field_.size(); ++i)
        out_ << "  " << i << ". " << *field_.at(i)
             << (tower_.isWeakened(field_.at(i)->id()) ? " (ослаблен)" : "") << '\n';

    std::string line;

    while (true) {
        out_ << "ACTION: 1 — one-shot, 2 — lightning, 3 — fire, 4 — zone (radius "
             << config::kZoneRadius << "), 0 — skip: ";
        if (!readLine(line)) return false;
        if (line == "1") {
            if (!chooseTarget()) return false;
            tower_.pointStrike();
            out_ << "One-shot strike: the target is destroyed.\n";
            break;
        } 
        else if (line == "2" || line == "3") {

            const Element element = (line == "2") ? Element::Lightning : Element::Fire;

            const std::size_t hit = tower_.elementStrike(element, field_.enemies());

            out_ << "Elemental strike (" << toString(element) << "): enemies HP decreased — " << hit << ".\n";

            break;
        } else if (line == "4") {
            const std::size_t hit = tower_.zoneStrike(field_.enemies());
            out_ << "Zone attack: enemies HP decreased — " << hit << ".\n";
            break;
        } else if (line == "0") {
            out_ << "The tower is waiting for enemies actions.\n";
            break;
        }
        out_ << "UNKNOWN.\n";
    }
    afterAttack();
    return true;
}

void Game::summary() {
    out_ << "-- STEP 3: report --\n"
         << "Tower HP: " << tower_.health() << '/' << tower_.maxHealth()
         << ". Enemies waves in queue: " << queue_.size() << ".\n"
         << "Enemies left: " << field_.size();
    for (const auto& [name, count] : field_.countByName())
        out_ << "; " << name << " ×" << count;

    out_ << "\nALL ENEMIES HP: " << field_.totalHealth() << '\n';
    out_ << "Debuffed enemies:";
    bool any = false;

    for (const EnemyPtr& enemy : field_.enemies()) {
        if (tower_.isWeakened(enemy->id())) {
            out_ << ' ' << enemy->label();
            any = true;
        }
    }

    out_ << (any ? "" : " nobody I guess? well, good luck, maybe next time") << '\n';
}

}