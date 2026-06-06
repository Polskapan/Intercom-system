#pragma once
#include <map>
#include <string>

// Объект 9: замок двери
class Lock {
public:
    Lock();

    void registerKey(const std::string& keyCode, int apartmentId);
    bool authenticate(const std::string& keyCode, int& outApartmentId) const;
    bool isOpen() const;
    void open();
    void close();

private:
    bool open_;
    std::map<std::string, int> keys_;
};