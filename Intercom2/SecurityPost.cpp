#include "SecurityPost.h"
#include <iostream>

SecurityPost::SecurityPost(const std::string& name) : name_(name) {}

void SecurityPost::receiveLog(const std::string& serializedLog) {
    lastReceivedLog_ = serializedLog;
    std::cout << "[SecurityPost:" << name_ << "] Получен суточный журнал.\n";
}

void SecurityPost::printLastReceived() const {
    if (lastReceivedLog_.empty()) {
        std::cout << "[SecurityPost:" << name_ << "] Журнал ещё не получен.\n";
        return;
    }
    std::cout << lastReceivedLog_;
}

const std::string& SecurityPost::getName() const {
    return name_;
}