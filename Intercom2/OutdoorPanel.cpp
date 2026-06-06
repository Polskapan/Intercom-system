#include "OutdoorPanel.h"
#include <iostream>
#include <stdexcept>

OutdoorPanel::OutdoorPanel()
    : speaker_("Подъезд (панель)"), microphone_("Подъезд (панель)") {
}

void OutdoorPanel::registerApartment(int apartmentId) {
    apartments_.insert(apartmentId);
}

bool OutdoorPanel::hasButton(int apartmentId) const {
    return apartments_.count(apartmentId) > 0;
}

void OutdoorPanel::transmitAudio(const std::string& sound) const {
    speaker_.play(sound);
}

std::string OutdoorPanel::receiveAudio(const std::string& visitorInput) const {
    return microphone_.capture(visitorInput);
}

Speaker& OutdoorPanel::getSpeaker() { return speaker_; }
Microphone& OutdoorPanel::getMicrophone() { return microphone_; }