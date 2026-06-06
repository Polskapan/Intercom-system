#pragma once
#include <string>

// Объект 6: пульт начальника охраны
class SecurityPost {
public:
    explicit SecurityPost(const std::string& name);

    void receiveLog(const std::string& serializedLog);
    void printLastReceived() const;
    const std::string& getName() const;

private:
    std::string name_;
    std::string lastReceivedLog_;
};