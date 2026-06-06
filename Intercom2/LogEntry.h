#pragma once
#include <string>
#include <ctime>

enum class LogEventType {
    KEY_OPEN,
    APARTMENT_OPEN,
    VISITOR_CALL
};

// Объект 1: запись журнала
class LogEntry {
public:
    LogEntry(LogEventType type, int apartmentId, std::time_t timestamp);

    LogEventType    getType()        const;
    int             getApartmentId() const;
    std::time_t     getTimestamp()   const;
    std::string     format()         const;

private:
    LogEventType type_;
    int          apartmentId_;
    std::time_t  timestamp_;
};