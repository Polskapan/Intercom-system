#include "Intercom.h"
#include <iostream>
#include <algorithm>
#include <stdexcept>

Intercom::Intercom(SecurityPost& securityPost)
    : securityPost_(securityPost) {
}

// --- Observer: управление подписчиками ---

void Intercom::subscribe(IObserver* observer, int apartmentId) {
    observers_.emplace_back(apartmentId, observer);
}

void Intercom::unsubscribe(int apartmentId) {
    observers_.erase(
        std::remove_if(observers_.begin(), observers_.end(),
            [apartmentId](const auto& p) { return p.first == apartmentId; }),
        observers_.end()
    );
}

// --- Регистрация ---

void Intercom::registerApartment(int apartmentId) {
    panel_.registerApartment(apartmentId);
}

void Intercom::registerKey(const std::string& keyCode, int apartmentId) {
    door_.getLock().registerKey(keyCode, apartmentId);
}

// --- Действия посетителя ---

void Intercom::visitorPressButton(int apartmentId) {
    if (!panel_.hasButton(apartmentId)) {
        std::cout << "[Домофон] Кнопка кв." << apartmentId << " не найдена.\n";
        return;
    }
    std::cout << "[Домофон] Посетитель нажал кнопку кв." << apartmentId << ".\n";
    recordEvent(visitorCallFactory_, apartmentId);
    notifyVisitorCall(apartmentId);
}

bool Intercom::openWithKey(const std::string& keyCode) {
    int aptId = 0;
    if (!door_.getLock().authenticate(keyCode, aptId)) {
        std::cout << "[Домофон] Неверный ключ.\n";
        return false;
    }
    std::cout << "[Домофон] Ключ кв." << aptId << " принят.\n";
    recordEvent(keyOpenFactory_, aptId);
    door_.open();
    notifyDoorOpened(aptId);
    return true;
}

// --- Действия жильца ---

void Intercom::openDoorFromApartment(int apartmentId) {
    recordEvent(aptOpenFactory_, apartmentId);
    door_.open();
    notifyDoorOpened(apartmentId);
}

// --- Суточная отправка ---

void Intercom::sendDailyLog() {
    if (log_.isEmpty()) {
        std::cout << "[Домофон] Журнал пуст, отправка пропущена.\n";
        return;
    }
    std::cout << "[Домофон] Отправка журнала на пульт охраны...\n";
    securityPost_.receiveLog(log_.serialize());
    log_.clear();
    std::cout << "[Домофон] Журнал обнулён.\n";
}

// --- Доступ к компонентам ---

Door& Intercom::getDoor() { return door_; }
const Door& Intercom::getDoor() const { return door_; }
OutdoorPanel& Intercom::getPanel() { return panel_; }
const AccessLog& Intercom::getLog()  const { return log_; }

// --- Приватные методы ---

void Intercom::notifyVisitorCall(int apartmentId) {
    for (auto& observerPair : observers_) {
        observerPair.second->onVisitorCall(apartmentId);
    }
}

void Intercom::notifyDoorOpened(int fromApartmentId) {
    for (auto& observerPair : observers_) {
        observerPair.second->onDoorOpened(fromApartmentId);
    }
}

void Intercom::recordEvent(const LogEntryFactory& factory, int apartmentId) {
    log_.addEntry(factory.create(apartmentId));
}