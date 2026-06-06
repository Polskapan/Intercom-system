#pragma once
#include "LogEntry.h"
#include <memory>

// Паттерн Factory Method: абстрактная фабрика записей журнала
class LogEntryFactory {
public:
    virtual ~LogEntryFactory() = default;
    virtual std::unique_ptr<LogEntry> create(int apartmentId) const = 0;
};

// Объект 2: фабрика — открытие ключом
class KeyOpenEntryFactory : public LogEntryFactory {
public:
    std::unique_ptr<LogEntry> create(int apartmentId) const override;
};

// Объект 3: фабрика — открытие из квартиры
class ApartmentOpenEntryFactory : public LogEntryFactory {
public:
    std::unique_ptr<LogEntry> create(int apartmentId) const override;
};

// Объект 4: фабрика — вызов посетителя
class VisitorCallEntryFactory : public LogEntryFactory {
public:
    std::unique_ptr<LogEntry> create(int apartmentId) const override;
};