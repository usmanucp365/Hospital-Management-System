#include "BillItem.h"
BillItem::BillItem(const std::string& label, int amount) : label_(label), amount_(amount) {}
std::string BillItem::getLabel() const { return label_; }
int BillItem::getAmount() const { return amount_; }
