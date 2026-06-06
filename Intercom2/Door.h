#pragma once
#include "Lock.h"
#include <string>

// Îבתוךע 10: הגונü ןמהתוחהא
class Door {
public:
    Door();

    Lock& getLock();
    bool        isOpen() const;
    void        open();
    void        close();
    std::string getStatus() const;

private:
    bool open_;
    Lock lock_;
};