#pragma once
#include <string>
// One charge that belongs to a bill.
class BillItem {
private:
    std::string label_;
    int amount_;
public:
    BillItem(const std::string& label, int amount);
    std::string getLabel() const;
    int getAmount() const;
};
