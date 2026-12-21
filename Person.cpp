#include "Person.h"
int Person::count_ = 0;
Person::Person(int id, const std::string& name, const std::string& password, const std::string& info)
    : id_(id), name_(name), password_(password), info_(info) { ++count_; }
Person::~Person() { --count_; }
int Person::getId() const { return id_; }
std::string Person::getName() const { return name_; }
std::string Person::getInfo() const { return info_; }
void Person::setInfo(const std::string& info) { info_ = info; }
bool Person::checkPassword(const std::string& p) const { return p == password_; }
int Person::getCount() { return count_; }
std::string Person::serialize() const {
    return role() + "|" + std::to_string(id_) + "|" + name_ + "|" + password_ + "|" + info_;
}
bool Person::allows(int) const { return false; }
