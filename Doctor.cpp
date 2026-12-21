#include "Doctor.h"
Doctor::Doctor(int id, const std::string& name, const std::string& password, const std::string& info)
    : Person(id, name, password, info) {}
std::string Doctor::role() const { return "Doctor"; }
bool Doctor::allows(int choice) const { return choice <= 3; }
int Doctor::fee() const { return 1500; }
