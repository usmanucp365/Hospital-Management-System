#pragma once
#include <string>
#include <vector>
// Safe console input and record splitting.
namespace Input {
    int number(const std::string& prompt, int low, int high);
    std::string text(const std::string& prompt);
    std::vector<std::string> split(const std::string& line, char sep);
}
