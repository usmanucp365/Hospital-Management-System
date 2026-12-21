#include "Input.h"
#include <cstdlib>
#include <iostream>
#include <sstream>

static std::string readLine() {
    std::string line;
    if (!std::getline(std::cin, line)) std::exit(0);
    return line;
}
int Input::number(const std::string& prompt, int low, int high) {
    while (true) {
        std::cout << prompt;
        std::istringstream in(readLine());
        int value;
        char extra;
        if (in >> value && !(in >> extra) && value >= low && value <= high) return value;
        std::cout << "Enter a number from " << low << " to " << high << ".\n";
    }
}
std::string Input::text(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string clean;
        for (char c : readLine())
            if (c != '|' && c != ';') clean += c;   // reserved file separators
        if (clean.find_first_not_of(" \t") != std::string::npos) return clean;
        std::cout << "This cannot be empty.\n";
    }
}
std::vector<std::string> Input::split(const std::string& line, char sep) {
    std::vector<std::string> parts;
    std::istringstream in(line);
    std::string part;
    while (std::getline(in, part, sep)) parts.push_back(part);
    return parts;
}
