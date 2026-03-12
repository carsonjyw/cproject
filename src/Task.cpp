#include "Task.h"

#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace {

std::vector<std::string> split(const std::string& text, char delimiter) {
    std::vector<std::string> parts;
    std::stringstream stream(text);
    std::string item;
    while (std::getline(stream, item, delimiter)) {
        parts.push_back(item);
    }
    return parts;
}

long long absoluteDayNumber(const SimpleDate& date) {
    const int a = (14 - date.month) / 12;
    const int y = date.year + 4800 - a;
    const int m = date.month + 12 * a - 3;
    return static_cast<long long>(date.day) + ((153LL * m + 2) / 5) + 365LL * y + y / 4 - y / 100 + y / 400 - 32045;
}

}

std::string SimpleDate::toString() const {
    std::ostringstream output;
    output << std::setw(4) << std::setfill('0') << year << '-' << std::setw(2) << std::setfill('0') << month << '-' << std::setw(2) << std::setfill('0') << day;
    return output.str();
}

bool SimpleDate::isValid() const {
    if (year < 2000 || month < 1 || month > 12 || day < 1 || day > 31) {
        return false;
    }
    static const int daysInMonth[] {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int maxDay = daysInMonth[month];
    const bool isLeapYear = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    if (month == 2 && isLeapYear) {
        maxDay = 29;
    }
    return day <= maxDay;
}

std::optional<SimpleDate> SimpleDate::parse(const std::string& text) {
    if (text.size() != 10 || text[4] != '-' || text[7] != '-') {
        return std::nullopt;
    }

    SimpleDate date;
    try {
        date.year = std::stoi(text.substr(0, 4));
        date.month = std::stoi(text.substr(5, 2));
        date.day = std::stoi(text.substr(8, 2));
    } catch (...) {
        return std::nullopt;
    }

    if (!date.isValid()) {
        return std::nullopt;
    }
    return date;
}

SimpleDate SimpleDate::today() {
    const auto now = std::chrono::system_clock::now();
    const std::time_t currentTime = std::chrono::system_clock::to_time_t(now);
    const std::tm localTime = *std::localtime(&currentTime);
    return SimpleDate {
        .year = localTime.tm_year + 1900,
        .month = localTime.tm_mon + 1,
        .day = localTime.tm_mday
    };
}

Task::Task(int id, std::string title, std::string subject, Priority priority, SimpleDate dueDate, std::optional<std::string> notes)
    : ids(id), titleName(std::move(title)), subjectString(std::move(subject)), priorityList(priority), dateDue(dueDate), notesString(std::move(notes)) {}

int Task::id() const noexcept {
    return ids;
}

const std::string& Task::title() const noexcept {
    return titleName;
}

const std::string& Task::subject() const noexcept {
    return subjectString;
}

Priority Task::priority() const noexcept {
    return priorityList;
}

const SimpleDate& Task::dueDate() const noexcept {
    return dateDue;
}

bool Task::completed() const noexcept {
    return hasCompleted;
}

const std::optional<std::string>& Task::notes() const noexcept {
    return notesString;
}

void Task::markDone() noexcept {
    hasCompleted = true;
}

bool Task::isOverdue(const SimpleDate& today) const noexcept {
    return !hasCompleted && (dateDue < today);
}

bool Task::isDueWithinDays(const SimpleDate& today, int days) const noexcept {
    if (hasCompleted) {
        return false;
    }

    const long long delta = absoluteDayNumber(dateDue) - absoluteDayNumber(today);
    return delta >= 0 && delta <= days;
}

std::string Task::displayString() const {
    std::ostringstream output;
    output << "[" << ids << "] " << titleName << " | Subject: " << subjectString << " | Priority: " << priorityToString(priorityList) << " | Due: " << dateDue.toString() << " | Status: " << (hasCompleted ? "Done" : "Pending");
    if (notesString.has_value() && !notesString->empty()) {
        output << " | Notes: " << *notesString;
    }
    return output.str();
}

std::string Task::serialize() const {
    std::ostringstream output;
    output << ids << '|' << titleName << '|' << subjectString << '|' << static_cast<int>(priorityList) << '|' << dateDue.toString() << '|' << (hasCompleted ? 1 : 0) << '|' << notesString.value_or("");
    return output.str();
}

std::optional<Task> Task::deserialize(const std::string& line) {
    const auto parts = split(line, '|');
    if (parts.size() < 7) {
        return std::nullopt;
    }
    try {
        const int id = std::stoi(parts[0]);
        const int priorityValue = std::stoi(parts[3]);
        const int completedValue = std::stoi(parts[5]);
        const auto dueDate = SimpleDate::parse(parts[4]);
        const auto priority = priorityFromInt(priorityValue);
        if (!dueDate.has_value() || !priority.has_value()) {
            return std::nullopt;
        }
        Task task {id, parts[1], parts[2], *priority, *dueDate,
                   parts[6].empty() ? std::optional<std::string> {} : std::optional<std::string> {parts[6]}};
        if (completedValue == 1) {
            task.markDone();
        }
        return task;
    } catch (...) {
        return std::nullopt;
    }
}

std::string Task::priorityToString(Priority priority) {
    switch (priority) {
        case Priority::Low:
            return "Low";
        case Priority::Medium:
            return "Medium";
        case Priority::High:
            return "High";
    }
    return "Unknown";
}

std::optional<Priority> Task::priorityFromInt(int value) {
    switch (value) {
        case 1:
            return Priority::Low;
        case 2:
            return Priority::Medium;
        case 3:
            return Priority::High;
        default:
            return std::nullopt;
    }
}
