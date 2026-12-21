#include "Department.h"
Department::Department(const std::string& name) : name_(name) {}
std::string Department::getName() const { return name_; }
void Department::addDoctor(const Doctor* doctor) { doctors_.push_back(doctor); }
void Department::print(std::ostream& out) const {
    out << name_ << " department:";
    for (const Doctor* d : doctors_) out << " " << d->getName() << ";";
    out << '\n';
}
