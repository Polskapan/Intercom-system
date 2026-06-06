#include "AccessLog.h"
#include <sstream>

void AccessLog::addEntry(std::unique_ptr<LogEntry> entry) {
    entries_.push_back(std::move(entry));
}

const std::vector<std::unique_ptr<LogEntry>>& AccessLog::getEntries() const {
    return entries_;
}

std::string AccessLog::serialize() const {
    std::ostringstream oss;
    oss << "=== ÆÓÐÍÀË ÄÎÌÎÔÎÍÀ (" << entries_.size() << " çàïèñåé) ===\n";
    for (const auto& entry : entries_) {
        oss << entry->format() << "\n";
    }
    oss << "=== ÊÎÍÅÖ ÆÓÐÍÀËÀ ===\n";
    return oss.str();
}

void AccessLog::clear() {
    entries_.clear();
}

bool AccessLog::isEmpty() const {
    return entries_.empty();
}