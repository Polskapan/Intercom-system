#pragma once
#include <string>

// Объект 8: микрофон
class Microphone {
public:
    explicit Microphone(const std::string& location);

    std::string capture(const std::string& input) const;
    const std::string& getLocation() const;

private:
    std::string location_;
};