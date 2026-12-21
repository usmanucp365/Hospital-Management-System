#include "Surgeon.h"
Surgeon::Surgeon(int id, const std::string& name, const std::string& password, const std::string& info)
    : Doctor(id, name, password, info) {}
std::string Surgeon::role() const { return "Surgeon"; }
bool Surgeon::allows(int choice) const { return choice <= 3; }
int Surgeon::fee() const { return 5000; }
