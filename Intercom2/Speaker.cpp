#include "Speaker.h"
#include <iostream>

Speaker::Speaker(const std::string& location) : location_(location) {}

void Speaker::play(const std::string& sound) const {
    std::cout << "[Динамик:" << location_ << "] " << sound << "\n";
}

const std::string& Speaker::getLocation() const {
    return location_;
}