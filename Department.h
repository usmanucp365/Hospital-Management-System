#pragma once
#include "Doctor.h"
#include <iostream>
#include <vector>
// Lists doctors it does not own (aggregation).
class Department {
private:
    std::string name_;
    std::vector<const Doctor*> doctors_;
public:
    explicit Department(const std::string& name);
    std::string getName() const;
    void addDoctor(const Doctor* doctor);
    void print(std::ostream& out) const;
};
