#pragma once
#include "Speaker.h"
#include "Microphone.h"
#include <set>

// Объект 11: наружная панель домофона
class OutdoorPanel {
public:
    OutdoorPanel();

    void registerApartment(int apartmentId);
    bool hasButton(int apartmentId) const;

    void        transmitAudio(const std::string& sound) const;
    std::string receiveAudio(const std::string& visitorInput) const;

    Speaker& getSpeaker();
    Microphone& getMicrophone();

private:
    std::set<int> apartments_;
    Speaker       speaker_;
    Microphone    microphone_;
};