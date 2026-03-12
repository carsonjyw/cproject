#pragma once

#include <atomic>
#include <string>
#include <thread>

class TaskManager;

class BackgroundService {
public:
    BackgroundService(TaskManager& manager, std::string dataFilePath);
    ~BackgroundService();
    void start();
    void stop();

private:
    void autoSaveLoop() const;
    void reminderLoop() const;
    TaskManager& manager;
    std::string dataFilePath;
    std::atomic<bool> running {false};
    std::thread autoSaveThread;
    std::thread reminderThread;
};