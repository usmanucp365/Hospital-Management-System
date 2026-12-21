#include "Admin.h"
Admin::Admin(int id, const std::string& name, const std::string& password, const std::string& info)
    : Person(id, name, password, info) {}
std::string Admin::role() const { return "Admin"; }
bool Admin::allows(int choice) const { return choice >= 1; }

