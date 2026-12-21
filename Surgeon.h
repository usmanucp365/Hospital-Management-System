#pragma once
#include "Doctor.h"
// A doctor with a higher fee.
class Surgeon : public Doctor {
public:
    Surgeon(int id, const std::string& name, const std::string& password, const std::string& info);
    std::string role() const override;
    bool allows(int choice) const override;
    int fee() const override;
};
