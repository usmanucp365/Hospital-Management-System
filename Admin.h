#pragma once
#include "Person.h"
// Front desk administrator.
class Admin : public Person {
public:
    Admin(int id, const std::string& name, const std::string& password, const std::string& info);
    std::string role() const override;
    bool allows(int choice) const override;

};
