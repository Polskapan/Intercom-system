#pragma once
#include "IObserver.h"
#include "Speaker.h"
#include "Microphone.h"
#include <functional>
#include <string>

// ќбъект 12: квартира (конкретный наблюдатель в паттерне Observer)
class Apartment : public IObserver {
public:
    explicit Apartment(int id);

    // --- Observer ---
    void onVisitorCall(int apartmentId) override;
    void onDoorOpened(int fromApartmentId) override;

    // ---  нопки квартиры ---
    void pressLink();   // —¬я«№     Ч установить/разорвать аудиосв€зь
    void pressBlock();  // ЅЋќ »–ќ¬ ј Ч вкл/выкл блокировку звонка
    void pressOpen();   // ќ“ –џ“№   Ч открыть дверь

    // --- —осто€ние ---
    int  getId()       const;
    bool isBlocked()   const;
    bool isTalking()   const;
    bool isRinging()   const;

    // Callback, который Intercom устанавливает при регистрации
    void setOpenCallback(std::function<void(int)> cb);

    Speaker& getSpeaker();
    Microphone& getMicrophone();

private:
    int    id_;
    bool   blocked_;
    bool   talking_;
    bool   ringing_;
    Speaker    speaker_;
    Microphone microphone_;
    std::function<void(int)> openCallback_;
};