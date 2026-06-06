#include "Apartment.h"
#include <iostream>
#include <stdexcept>

Apartment::Apartment(int id)
    : id_(id)
    , blocked_(false)
    , talking_(false)
    , ringing_(false)
    , speaker_(" в." + std::to_string(id))
    , microphone_(" в." + std::to_string(id))
{
}

// --- Observer: получение событий от домофона ---

void Apartment::onVisitorCall(int apartmentId) {
    if (apartmentId != id_) return;
    if (blocked_) {
        std::cout << "[ в." << id_ << "] Ѕлокировка включена Ч звонок не подаЄтс€.\n";
        return;
    }
    ringing_ = true;
    speaker_.play("*«¬ќЌќ * ѕосетитель у двери!");
}

void Apartment::onDoorOpened(int fromApartmentId) {
    if (fromApartmentId == id_) return; // сами открыли Ч уже знаем
    std::cout << "[ в." << id_ << "] ƒверь открыта квартирой " << fromApartmentId << ".\n";
}

// ---  нопки квартиры ---

void Apartment::pressLink() {
    if (!ringing_ && !talking_) {
        std::cout << "[ в." << id_ << "] Ќет активного вызова.\n";
        return;
    }
    talking_ = !talking_;
    if (talking_) {
        ringing_ = false;
        std::cout << "[ в." << id_ << "] —в€зь установлена.\n";
        speaker_.play("«дравствуйте, кто там?");
    }
    else {
        std::cout << "[ в." << id_ << "] —в€зь разорвана.\n";
    }
}

void Apartment::pressBlock() {
    blocked_ = !blocked_;
    std::cout << "[ в." << id_ << "] Ѕлокировка "
        << (blocked_ ? "включена" : "выключена") << ".\n";
    if (blocked_ && ringing_) {
        ringing_ = false;
        talking_ = false;
    }
}

void Apartment::pressOpen() {
    if (!openCallback_) {
        throw std::logic_error(" в." + std::to_string(id_) + ": openCallback не установлен");
    }
    std::cout << "[ в." << id_ << "] Ќажата кнопка ќ“ –џ“№.\n";
    talking_ = false;
    ringing_ = false;
    openCallback_(id_);
}

// --- —осто€ние ---

int  Apartment::getId()      const { return id_; }
bool Apartment::isBlocked()  const { return blocked_; }
bool Apartment::isTalking()  const { return talking_; }
bool Apartment::isRinging()  const { return ringing_; }

void Apartment::setOpenCallback(std::function<void(int)> cb) {
    openCallback_ = std::move(cb);
}

Speaker& Apartment::getSpeaker() { return speaker_; }
Microphone& Apartment::getMicrophone() { return microphone_; }