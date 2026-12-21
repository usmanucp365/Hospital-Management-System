#pragma once
#include "BillItem.h"
#include <vector>
// A patient's bill; it owns its items (composition).
class Bill {
private:
    int id_, patientId_;
    std::vector<BillItem> items_;
public:
    Bill(int id, int patientId);
    int getId() const;
    int getPatientId() const;
    int total() const;
    Bill& operator+=(const BillItem& item);
    std::string receipt() const;
    std::string serialize() const;
};
