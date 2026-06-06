#pragma once
#include "LogEntry.h"
#include <vector>
#include <memory>
#include <string>

// Объект 5: журнал доступа
class AccessLog {
public:
    void addEntry(std::unique_ptr<LogEntry> entry);

    const std::vector<std::unique_ptr<LogEntry>>& getEntries() const;
    std::string serialize() const;
    void clear();
    bool isEmpty() const;

private:
    std::vector<std::unique_ptr<LogEntry>> entries_;
};