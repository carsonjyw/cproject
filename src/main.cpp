#include "BackgroundService.h"
#include "Storage.h"
#include "TaskManager.h"
#include <iostream>
#include <limits>
#include <optional>
#include <ranges>
#include <string>
#include <vector>

namespace {

void printMenu() {
    std::cout << "\n==== Smart Study Planner ====\n" << "1. Add task\n" << "2. List all tasks\n" << "3. List pending tasks\n" << "4. Mark task as done\n" << "5. Remove task\n" << "6. Sort tasks by priority and due date\n" << "7. Show statistics\n" << "8. Save now\n" << "9. Exit\n" << "Choose an option: ";
}

std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string value;
    std::getline(std::cin, value);
    return value;
}

int readInt(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        int value {};
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }

        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid number. Try again.\n";
    }
}

Priority readPriority() {
    while (true) {
        const int value = readInt("Priority (1 = Low, 2 = Medium, 3 = High): ");
        const auto priority = Task::priorityFromInt(value);
        if (priority.has_value()) {
            return *priority;
        }
        std::cout << "Invalid priority. Try again.\n";
    }
}

SimpleDate readDate() {
    while (true) {
        const auto text = readLine("Due date (YYYY-MM-DD): ");
        const auto date = SimpleDate::parse(text);
        if (date.has_value()) {
            return *date;
        }
        std::cout << "Invalid date. Try again.\n";
    }
}

void addTask(TaskManager& manager) {
    const auto title = readLine("Title: ");
    const auto subject = readLine("Subject: ");
    const auto priority = readPriority();
    const auto dueDate = readDate();
    const auto notes = readLine("Notes (optional, press Enter to skip): ");

    const int id = manager.addTask(
        title,
        subject,
        priority,
        dueDate,
        notes.empty() ? std::nullopt : std::optional<std::string> {notes});

    std::cout << "Task added with id " << id << ".\n";
}

void listTasks(const std::vector<Task>& tasks) {
    if (tasks.empty()) {
        std::cout << "No tasks found.\n";
        return;
    }

    for (const auto& task : tasks) {
        std::cout << task.displayString() << '\n';
    }
}

void listPendingTasks(const TaskManager& manager) {
    const auto tasks = manager.snapshot();
    std::vector<Task> pending;

    for (const auto& task : tasks | std::views::filter([](const Task& item) {
             return !item.completed();
         })) {
        pending.push_back(task);
    }

    listTasks(pending);
}

void markTaskDone(TaskManager& manager) {
    const int id = readInt("Task id to mark done: ");
    if (manager.markTaskDone(id)) {
        std::cout << "Task marked as done.\n";
    } else {
        std::cout << "Task id not found.\n";
    }
}

void removeTask(TaskManager& manager) {
    const int id = readInt("Task id to remove: ");
    if (manager.removeTask(id)) {
        std::cout << "Task removed.\n";
    } else {
        std::cout << "Task id not found.\n";
    }
}

void showStatistics(const TaskManager& manager) {
    const auto total = manager.totalTasks();
    const auto completed = manager.completedTasks();
    const auto pending = total - completed;
    const auto dueSoon = manager.dueWithinDays(1).size();

    std::cout << "\nStatistics\n" << "- Total tasks: " << total << '\n' << "- Completed tasks: " << completed << '\n' << "- Pending tasks: " << pending << '\n' << "- Due within 1 day: " << dueSoon << '\n';
}

}

int main() {
    const std::string dataFile = "data/tasks.txt";
    TaskManager manager;
    manager.replaceAll(Storage::load(dataFile));
    BackgroundService backgroundService(manager, dataFile);
    backgroundService.start();
    bool running = true;
    while (running) {
        printMenu();
        const int choice = readInt("");
        switch (choice) {
            case 1:
                addTask(manager);
                break;
            case 2:
                listTasks(manager.snapshot());
                break;
            case 3:
                listPendingTasks(manager);
                break;
            case 4:
                markTaskDone(manager);
                break;
            case 5:
                removeTask(manager);
                break;
            case 6:
                manager.sortByPriorityAndDate();
                std::cout << "Tasks sorted by priority and due date.\n";
                break;
            case 7:
                showStatistics(manager);
                break;
            case 8:
                if (Storage::save(dataFile, manager.snapshot())) {
                    std::cout << "Tasks saved.\n";
                } else {
                    std::cout << "Failed to save tasks.\n";
                }
                break;
            case 9:
                Storage::save(dataFile, manager.snapshot());
                std::cout << "Goodbye.\n";
                running = false;
                break;
            default:
                std::cout << "Invalid option. Try again.\n";
                break;
        }
    }
    return 0;
}
