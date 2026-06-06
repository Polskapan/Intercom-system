#include "Door.h"
#include <iostream>

Door::Door() : open_(false) {}

Lock& Door::getLock() { return lock_; }

bool Door::isOpen() const { return open_; }

void Door::open() {
    open_ = true;
    lock_.open();
    std::cout << "[Дверь] Дверь открыта.\n";
}

void Door::close() {
    open_ = false;
    lock_.close();
    std::cout << "[Дверь] Дверь закрыта.\n";
}

std::string Door::getStatus() const {
    return open_ ? "открыта" : "закрыта";
}