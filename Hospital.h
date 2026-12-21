#pragma once
#include "Appointment.h"
#include "Bill.h"
#include "Person.h"
#include "Repository.h"
// Controls login, menus and file storage.
class Hospital {
private:
    Repository<Person> people_;
    Repository<Appointment> appointments_;
    Repository<Bill> bills_;
    void load();
    void save() const;
    void report(std::ostream& out) const;
    void session(const Person& user);
    void handle(int choice);
    void addPerson(const std::string& role);
    Person* pickPatient() const;
    void book();
    void createBill();
    void remove(bool patient);
public:
    void run();
};
