#include "LogEntry.h"
#include <sstream>
#include <iomanip>

LogEntry::LogEntry(LogEventType type, int apartmentId, std::time_t timestamp)
    : type_(type), apartmentId_(apartmentId), timestamp_(timestamp) {
}

LogEventType LogEntry::getType() const { return type_; }
int          LogEntry::getApartmentId() const { return apartmentId_; }
std::time_t  LogEntry::getTimestamp() const { return timestamp_; }

std::string LogEntry::format() const {
    std::tm tm;
    localtime_s(&tm, &timestamp_);
    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S") << " | ";

    switch (type_) {
    case LogEventType::KEY_OPEN:
        oss << "[ÊËÞ×]     Êâ. " << apartmentId_ << " îòêðûëà çàìîê êëþ÷îì";
        break;
    case LogEventType::APARTMENT_OPEN:
        oss << "[ÎÒÊÐÛÒÜ]  Êâ. " << apartmentId_ << " íàæàëà êíîïêó ÎÒÊÐÛÒÜ";
        break;
    case LogEventType::VISITOR_CALL:
        oss << "[ÂÛÇÎÂ]    Ïîñåòèòåëü âûçâàë êâ. " << apartmentId_;
        break;
    }
    return oss.str();
}