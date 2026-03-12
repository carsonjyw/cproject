#include "BackgroundService.h"
#include "Storage.h"
#include <chrono>
#include <iostream>
#include <thread>
#include "TaskManager.h"

BackgroundService::BackgroundService(TaskManager& manager, std::string dataFilePath)
    : manager(manager), dataFilePath(std::move(dataFilePath)) {}

BackgroundService::~BackgroundService() {
    stop();
}

void BackgroundService::start() {
    if (running.exchange(true)) {
        return;
    }
    autoSaveThread = std::thread([this] {
        autoSaveLoop();
    });
    reminderThread = std::thread([this] {
        reminderLoop();
    });
}

void BackgroundService::stop() {
    if (!running.exchange(false)) {
        return;
    }
    if (autoSaveThread.joinable()) {
        autoSaveThread.join();
    }
    if (reminderThread.joinable()) {
        reminderThread.join();
    }
}

void BackgroundService::autoSaveLoop() const {
    using namespace std::chrono_literals;
    while (running) {
        std::this_thread::sleep_for(20s);
        if (!running) {
            break;
        }
        const auto tasks = manager.snapshot();
        const bool success = Storage::save(dataFilePath, tasks);
        if (success) {
            std::cout << "\nAutoSaved - Tasks saved to disk.\n";
        }
    }
}

void BackgroundService::reminderLoop() const {
    using namespace std::chrono_literals;
    while (running) {
        std::this_thread::sleep_for(15s);
        if (!running) {
            break;
        }
        const auto dueSoon = manager.dueWithinDays(1);
        if (!dueSoon.empty()) {
            std::cout << "\nReminder! You have " << dueSoon.size() << " task(s) due within 1 day:\n";
            for (const auto& task : dueSoon) {
                std::cout << "  - " << task.displayString() << '\n';
            }
        }
    }
}