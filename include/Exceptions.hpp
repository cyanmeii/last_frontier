#ifndef LF_EXCEPTIONS_HPP
#define LF_EXCEPTIONS_HPP

#include <cstddef>
#include <exception>
#include <string>
#include <utility>

namespace lf {

class GameException : public std::exception {
public:
    explicit GameException(std::string message)
        : message_(std::move(message)) {}
    const char* what() const noexcept override {
        return message_.c_str();
    }
private:
    std::string message_;
};

class WaveParseError : public GameException {
public:
    explicit WaveParseError(const std::string& details)
        : GameException("ошибка разбора волны: " + details) {}
};

class EnemyNotFound : public GameException {
public:
    explicit EnemyNotFound(std::size_t number)
        : GameException("враг номер " + std::to_string(number)
                        + " не найден — цель потеряна из виду") {}
};

}

#endif