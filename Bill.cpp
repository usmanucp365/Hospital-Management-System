#include "Bill.h"
Bill::Bill(int id, int patientId) : id_(id), patientId_(patientId) {}
int Bill::getId() const { return id_; }
int Bill::getPatientId() const { return patientId_; }
int Bill::total() const {
    int sum = 0;
    for (const BillItem& i : items_) sum += i.getAmount();
    return sum;
}
Bill& Bill::operator+=(const BillItem& item) { items_.push_back(item); return *this; }
std::string Bill::receipt() const {
    std::string s = "Bill #" + std::to_string(id_) + " for patient " + std::to_string(patientId_) + "\n";
    for (const BillItem& i : items_) s += "  " + i.getLabel() + ": Rs " + std::to_string(i.getAmount()) + "\n";
    return s + "  Total: Rs " + std::to_string(total()) + "\n";
}
std::string Bill::serialize() const {
    std::string s = std::to_string(id_) + "|" + std::to_string(patientId_) + "|";
    for (const BillItem& i : items_) s += i.getLabel() + ":" + std::to_string(i.getAmount()) + ";";
    return s;
}
