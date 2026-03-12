#include "TaskManager.h"
#include "Utils.h"
#include <algorithm>
#include <ranges>
#include <utility>

int TaskManager::addTask(std::string title, std::string subject, Priority priority, SimpleDate dueDate, std::optional<std::string> notes) {
    std::lock_guard lock(mutex);
    const int assignedId = nextId++;
    tasks.push_back(std::make_unique<Task>(assignedId, std::move(title), std::move(subject), priority, dueDate, std::move(notes)));
    return assignedId;
}

bool TaskManager::removeTask(int id) {
    std::lock_guard lock(mutex);
    const auto index = findIndexByIdUnlocked(id);
    if (!index.has_value()) {
        return false;
    }
    tasks.erase(tasks.begin() + static_cast<std::ptrdiff_t>(*index));
    return true;
}

bool TaskManager::markTaskDone(int id) {
    std::lock_guard lock(mutex);
    const auto index = findIndexByIdUnlocked(id);
    if (!index.has_value()) {
        return false;
    }
    tasks[*index]->markDone();
    return true;
}

void TaskManager::replaceAll(std::vector<Task> tasks) {
    std::lock_guard lock(mutex);
    this->tasks.clear();
    nextId = 1;
    for (const auto& task : tasks) {
        nextId = std::max(nextId, task.id() + 1);
        this->tasks.push_back(std::make_unique<Task>(task));
    }
}

std::vector<Task> TaskManager::snapshot() const {
    std::lock_guard lock(mutex);

    std::vector<Task> copy;
    copy.reserve(tasks.size());
    for (const auto& task : tasks) {
        copy.push_back(*task);
    }
    return copy;
}

std::size_t TaskManager::totalTasks() const {
    std::lock_guard lock(mutex);
    return tasks.size();
}

std::size_t TaskManager::completedTasks() const {
    std::lock_guard lock(mutex);
    return utils::count_if(tasks, [](const auto& taskPtr) {
        return taskPtr->completed();
    });
}

std::vector<Task> TaskManager::dueWithinDays(int days) const {
    const SimpleDate today = SimpleDate::today();
    const auto tasks = snapshot();

    std::vector<Task> dueSoon;
    for (const auto& task : tasks | std::views::filter([&](const Task& item) {
             return item.isDueWithinDays(today, days);
         })) {
        dueSoon.push_back(task);
    }

    return dueSoon;
}

void TaskManager::sortByPriorityAndDate() {
    std::lock_guard lock(mutex);
    std::sort(tasks.begin(), tasks.end(), [](const auto& left, const auto& right) {
        if (left->priority() != right->priority()) {
            return static_cast<int>(left->priority()) > static_cast<int>(right->priority());
        }
        if (left->dueDate() != right->dueDate()) {
            return left->dueDate() < right->dueDate();
        }
        return left->id() < right->id();
    });
}

std::optional<std::size_t> TaskManager::findIndexByIdUnlocked(int id) const {
    return utils::find_index_if(tasks, [id](const auto& taskPtr) {
        return taskPtr->id() == id;
    });
}
