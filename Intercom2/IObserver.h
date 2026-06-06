#pragma once

// Интерфейс наблюдателя для системы домофона
class IObserver {
public:
    virtual ~IObserver() = default;

    // Вызывается при звонке в квартиру
    virtual void onVisitorCall(int apartmentId) = 0;

    // Вызывается при открытии двери
    virtual void onDoorOpened(int fromApartmentId) = 0;
};