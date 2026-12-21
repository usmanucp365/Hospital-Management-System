#include "Hospital.h"
#include <exception>
#include <iostream>
int main() {
    try {
        Hospital hospital;
        hospital.run();
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
