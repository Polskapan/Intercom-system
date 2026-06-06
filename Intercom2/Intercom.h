#pragma once
#include "IObserver.h"
#include "Door.h"
#include "OutdoorPanel.h"
#include "AccessLog.h"
#include "LogEntryFactory.h"
#include "SecurityPost.h"
#include <vector>
#include <utility>

// Объект 13: домофон — субъект (Subject) паттерна Observer
class Intercom {
public:
    explicit Intercom(SecurityPost& securityPost);

    // --- Управление подписчиками (Observer) ---
    void subscribe(IObserver* observer, int apartmentId);
    void unsubscribe(int apartmentId);

    // --- Регистрация квартир и ключей ---
    void registerApartment(int apartmentId);
    void registerKey(const std::string& keyCode, int apartmentId);

    // --- Действия посетителя ---
    void visitorPressButton(int apartmentId);
    bool openWithKey(const std::string& keyCode);

    // --- Действия жильца (вызывается из Apartment через callback) ---
    void openDoorFromApartment(int apartmentId);

    // --- Суточная отправка журнала ---
    void sendDailyLog();

    // --- Доступ к компонентам ---
    Door& getDoor();
    const Door& getDoor() const;
    OutdoorPanel& getPanel();
    const AccessLog& getLog() const;

private:
    void notifyVisitorCall(int apartmentId);
    void notifyDoorOpened(int fromApartmentId);
    void recordEvent(const LogEntryFactory& factory, int apartmentId);

    Door         door_;
    OutdoorPanel panel_;
    AccessLog    log_;
    SecurityPost& securityPost_;

    std::vector<std::pair<int, IObserver*>> observers_;

    // Фабрики (Factory Method) — хранятся как члены, чтобы не создавать временные объекты
    KeyOpenEntryFactory      keyOpenFactory_;
    ApartmentOpenEntryFactory aptOpenFactory_;
    VisitorCallEntryFactory  visitorCallFactory_;
};