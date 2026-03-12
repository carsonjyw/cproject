#include "Storage.h"
#include <fstream>
#include <iostream>
#include <string>

bool Storage::save(const std::string& filename, const std::vector<Task>& tasks) {
    std::ofstream output(filename);
    if (!output) {
        return false;
    }
    for (const auto& task : tasks) {
        output << task.serialize() << '\n';
    }
    return true;
}

std::vector<Task> Storage::load(const std::string& filename) {
    std::ifstream input(filename);
    if (!input) {
        return {};
    }
    std::vector<Task> tasks;
    std::string line;
    while (std::getline(input, line)) {
        if (line.empty()) {
            continue;
        }
        const auto task = Task::deserialize(line);
        if (task.has_value()) {
            tasks.push_back(*task);
        }
    }
    return tasks;
}
