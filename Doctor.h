#pragma once
#include "Person.h"
// A consulting doctor.
class Doctor : public Person {
public:
    Doctor(int id, const std::string& name, const std::string& password, const std::string& info);
    std::string role() const override;
    bool allows(int choice) const override;
    virtual int fee() const;
};
