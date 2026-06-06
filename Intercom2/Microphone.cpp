#include "Microphone.h"
#include <iostream>

Microphone::Microphone(const std::string& location) : location_(location) {}

std::string Microphone::capture(const std::string& input) const {
    std::cout << "[Микрофон:" << location_ << "] Захват звука: \"" << input << "\"\n";
    return input;
}

const std::string& Microphone::getLocation() const {
    return location_;
}