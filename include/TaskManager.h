#pragma once
#include "Task.h"
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <vector>

class TaskManager {
public:
    int addTask(std::string title, std::string subject, Priority priority, SimpleDate dueDate, std::optional<std::string> notes = std::nullopt);
    bool removeTask(int id);
    bool markTaskDone(int id);
    void replaceAll(std::vector<Task> tasks);
    std::vector<Task> snapshot() const;
    std::size_t totalTasks() const;
    std::size_t completedTasks() const;
    std::vector<Task> dueWithinDays(int days) const;
    void sortByPriorityAndDate();

private:
    std::optional<std::size_t> findIndexByIdUnlocked(int id) const;
    mutable std::mutex mutex;
    std::vector<std::unique_ptr<Task>> tasks;
    int nextId {1};
};
