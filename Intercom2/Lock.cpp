#include "Lock.h"
#include <iostream>

Lock::Lock() : open_(false) {}

void Lock::registerKey(const std::string& keyCode, int apartmentId) {
    keys_[keyCode] = apartmentId;
}

bool Lock::authenticate(const std::string& keyCode, int& outApartmentId) const {
    auto it = keys_.find(keyCode);
    if (it != keys_.end()) {
        outApartmentId = it->second;
        return true;
    }
    return false;
}

bool Lock::isOpen() const { return open_; }
void Lock::open() { open_ = true;  std::cout << "[Замок] Открыт.\n"; }
void Lock::close() { open_ = false; std::cout << "[Замок] Закрыт.\n"; }