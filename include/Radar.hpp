#ifndef LF_RADAR_HPP
#define LF_RADAR_HPP

#include <iosfwd>
#include <memory>
#include <string>
#include <vector>

#include "Enemy.hpp"

namespace lf {

class Radar {
public:
    void track(const EnemyPtr& enemy);
    void prune();
    void report(std::ostream& os);
    void announceLost(std::ostream& os);

private:
    struct Track {
        std::weak_ptr<Enemy> ref;
        std::string label;
    };
    std::vector<Track> tracks_;
};

}

#endif