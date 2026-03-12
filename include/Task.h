#pragma once
#include <compare>
#include <optional>
#include <string>

struct SimpleDate {
    int year {0};
    int month {0};
    int day {0};
    std::string toString() const;
    bool isValid() const;
    std::strong_ordering operator<=>(const SimpleDate& other) const = default;
    static std::optional<SimpleDate> parse(const std::string& text);
    static SimpleDate today();
};

enum class Priority {
    Low = 1,
    Medium = 2,
    High = 3
};

class Task {
public:
    Task(int id, std::string title, std::string subject, Priority priority, SimpleDate dueDate, std::optional<std::string> notes = std::nullopt);
    int id() const noexcept;
    const std::string& title() const noexcept;
    const std::string& subject() const noexcept;
    Priority priority() const noexcept;
    const SimpleDate& dueDate() const noexcept;
    bool completed() const noexcept;
    const std::optional<std::string>& notes() const noexcept;
    void markDone() noexcept;
    bool isOverdue(const SimpleDate& today) const noexcept;
    bool isDueWithinDays(const SimpleDate& today, int days) const noexcept;
    std::string displayString() const;
    std::string serialize() const;
    static std::optional<Task> deserialize(const std::string& line);
    static std::string priorityToString(Priority priority);
    static std::optional<Priority> priorityFromInt(int value);

private:
    int ids;
    std::string titleName;
    std::string subjectString;
    Priority priorityList;
    SimpleDate dateDue;
    bool hasCompleted {false};
    std::optional<std::string> notesString;
};
