#pragma once
#include "Person.h"
// A patient; cannot log in.
class Patient : public Person {
public:
    Patient(int id, const std::string& name, const std::string& password, const std::string& info);
    std::string role() const override;
    bool allows(int choice) const override;

};
