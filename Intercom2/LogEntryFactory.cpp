#include "LogEntryFactory.h"
#include <ctime>

// KeyOpenEntryFactory
std::unique_ptr<LogEntry> KeyOpenEntryFactory::create(int apartmentId) const {
    return std::make_unique<LogEntry>(LogEventType::KEY_OPEN, apartmentId, std::time(nullptr));
}

// ApartmentOpenEntryFactory
std::unique_ptr<LogEntry> ApartmentOpenEntryFactory::create(int apartmentId) const {
    return std::make_unique<LogEntry>(LogEventType::APARTMENT_OPEN, apartmentId, std::time(nullptr));
}

// VisitorCallEntryFactory
std::unique_ptr<LogEntry> VisitorCallEntryFactory::create(int apartmentId) const {
    return std::make_unique<LogEntry>(LogEventType::VISITOR_CALL, apartmentId, std::time(nullptr));
}