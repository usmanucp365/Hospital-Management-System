#include "Patient.h"
Patient::Patient(int id, const std::string& name, const std::string& password, const std::string& info)
    : Person(id, name, password, info) {}
std::string Patient::role() const { return "Patient"; }
bool Patient::allows(int choice) const { return choice < 0; }

