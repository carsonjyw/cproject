#pragma once
#include "Task.h"
#include <string>
#include <vector>

class Storage {
public:
    static bool save(const std::string& filename, const std::vector<Task>& tasks);
    static std::vector<Task> load(const std::string& filename);
};
