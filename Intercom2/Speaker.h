#pragma once
#include <string>

// Объект 7: динамик
class Speaker {
public:
    explicit Speaker(const std::string& location);

    void play(const std::string& sound) const;
    const std::string& getLocation() const;

private:
    std::string location_;
};