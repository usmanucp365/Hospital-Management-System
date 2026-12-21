#include "Hospital.h"
#include "Admin.h"
#include "Department.h"
#include "Input.h"
#include "Patient.h"
#include "Surgeon.h"
#include <fstream>
#include <stdexcept>

static Person* makePerson(const std::string& role, int id, const std::string& name,
        const std::string& pw, const std::string& info) {
    if (role == "Admin") return new Admin(id, name, pw, info);
    if (role == "Doctor") return new Doctor(id, name, pw, info);
    if (role == "Surgeon") return new Surgeon(id, name, pw, info);
    return new Patient(id, name, pw, info);
}
void Hospital::load() {
    std::string line;
    std::ifstream people("data/people.txt");
    while (std::getline(people, line)) {
        auto p = Input::split(line, '|');
        if (p.size() != 5) throw std::runtime_error("Bad person record");
        people_.add(makePerson(p[0], std::stoi(p[1]), p[2], p[3], p[4]));
    }
    std::ifstream appointments("data/appointments.txt");
    Appointment a;
    while (appointments >> a) appointments_.add(new Appointment(a));
    std::ifstream bills("data/bills.txt");
    while (std::getline(bills, line)) {
        auto p = Input::split(line, '|');
        if (p.size() != 3) throw std::runtime_error("Bad bill record");
        Bill* bill = new Bill(std::stoi(p[0]), std::stoi(p[1]));
        bills_.add(bill);
        for (const auto& item : Input::split(p[2], ';')) {
            auto colon = item.rfind(':');
            *bill += BillItem(item.substr(0, colon), std::stoi(item.substr(colon + 1)));
        }
    }
    if (people_.all().empty()) people_.add(new Admin(1, "Admin", "admin123", "Front desk"));
}
void Hospital::save() const {
    std::ofstream people("data/people.txt"), appointments("data/appointments.txt"), bills("data/bills.txt");
    if (!people || !appointments || !bills) throw std::runtime_error("Cannot write to the data folder");
    for (const Person* p : people_.all()) people << p->serialize() << '\n';
    for (const Appointment* a : appointments_.all()) appointments << *a << '\n';
    for (const Bill* b : bills_.all()) bills << b->serialize() << '\n';
}
void Hospital::report(std::ostream& out) const {
    out << "\nPeople on record: " << Person::getCount() << '\n';
    for (const Person* p : people_.all())
        out << p->getId() << " " << p->getName() << " (" << p->role() << ", " << p->getInfo() << ")\n";
    std::vector<Department> departments;
    for (const Person* p : people_.all()) {
        const Doctor* d = dynamic_cast<const Doctor*>(p);
        if (!d) continue;
        std::size_t i = 0;
        while (i < departments.size() && departments[i].getName() != d->getInfo()) ++i;
        if (i == departments.size()) departments.emplace_back(d->getInfo());
        departments[i].addDoctor(d);
    }
    for (const Department& d : departments) d.print(out);
    out << "Appointments (id|patient|doctor|date|hour)\n";
    for (const Appointment* a : appointments_.all()) out << *a << '\n';
    for (const Bill* b : bills_.all()) out << b->receipt();
}
Person* Hospital::pickPatient() const {
    Person* p = people_.find(Input::number("Patient ID: ", 1, 1000000));
    if (p && p->role() == "Patient") return p;
    std::cout << "Patient not found.\n";
    return nullptr;
}
void Hospital::addPerson(const std::string& role) {
    std::string name = Input::text("Name: ");
    std::string pw = role == "Patient" ? "-" : Input::text("Password: ");
    std::string info = Input::text(role == "Patient" ? "Illness: " : "Department: ");
    int id = people_.nextId();
    people_.add(makePerson(role, id, name, pw, info));
    std::cout << "New ID: " << id << '\n';
}
void Hospital::book() {
    Person* patient = pickPatient();
    if (!patient) return;
    int doctor = Input::number("Doctor ID: ", 1, 1000000);
    if (!dynamic_cast<Doctor*>(people_.find(doctor))) { std::cout << "Doctor not found.\n"; return; }
    int day = Input::number("Day: ", 1, 31);
    int month = Input::number("Month: ", 1, 12);
    int year = Input::number("Year: ", 2026, 2030);
    int longest = month == 2 ? (year % 4 == 0 ? 29 : 28)
        : (month == 4 || month == 6 || month == 9 || month == 11) ? 30 : 31;
    if (day > longest) { std::cout << "That date does not exist.\n"; return; }
    std::string date = std::to_string(day) + "/" + std::to_string(month) + "/" + std::to_string(year);
    Appointment a(appointments_.nextId(), patient->getId(), doctor, date, Input::number("Hour (9-17): ", 9, 17));
    for (const Appointment* other : appointments_.all())
        if (*other == a) { std::cout << "Doctor is already booked then.\n"; return; }
    appointments_.add(new Appointment(a));
    std::cout << "Booked, appointment ID " << a.getId() << '\n';
}
void Hospital::createBill() {
    Person* patient = pickPatient();
    if (!patient) return;
    Doctor* doctor = dynamic_cast<Doctor*>(people_.find(Input::number("Doctor ID: ", 1, 1000000)));
    if (!doctor) { std::cout << "Doctor not found.\n"; return; }
    Bill* bill = new Bill(bills_.nextId(), patient->getId());
    bills_.add(bill);
    *bill += BillItem("Consultation", doctor->fee());
    int other = Input::number("Other charges (0 if none): ", 0, 1000000);
    if (other > 0) *bill += BillItem("Other charges", other);
    std::ofstream file("data/receipt_" + std::to_string(bill->getId()) + ".txt");
    if (!file) throw std::runtime_error("Cannot create receipt");
    file << bill->receipt();
    std::cout << bill->receipt();
}
void Hospital::remove(bool patient) {
    int id = Input::number("ID to delete: ", 1, 1000000);
    Person* p = people_.find(id);
    bool match = p && (patient ? p->role() == "Patient" : dynamic_cast<Doctor*>(p) != nullptr);
    if (!match) { std::cout << "Not found.\n"; return; }
    for (const Appointment* a : appointments_.all())
        if (a->getPatientId() == id || a->getDoctorId() == id) { std::cout << "Cancel their appointments first.\n"; return; }
    for (const Bill* b : bills_.all())
        if (b->getPatientId() == id) { std::cout << "Patient has billing records.\n"; return; }
    people_.remove(id);
    std::cout << "Deleted.\n";
}
void Hospital::handle(int choice) {
    if (choice == 1) {
        report(std::cout);
        std::ofstream file("data/report.txt");
        if (!file) throw std::runtime_error("Cannot create report");
        report(file);
    }
    else if (choice == 2) {
        if (Person* p = pickPatient()) std::cout << p->getName() << ", illness: " << p->getInfo() << '\n';
    }
    else if (choice == 3) { if (Person* p = pickPatient()) p->setInfo(Input::text("New illness: ")); }
    else if (choice == 4) addPerson("Patient");
    else if (choice == 5) book();
    else if (choice == 6) {
        bool done = appointments_.remove(Input::number("Appointment ID: ", 1, 1000000));
        std::cout << (done ? "Cancelled.\n" : "Not found.\n");
    }
    else if (choice == 7) createBill();
    else if (choice == 8) addPerson(Input::number("1 Doctor, 2 Surgeon: ", 1, 2) == 1 ? "Doctor" : "Surgeon");
    else remove(choice == 9);
}
void Hospital::session(const Person& user) {
    const char* menu[] = { "View report", "Search patient", "Update patient", "Add patient", "Book appointment",
        "Cancel appointment", "Create bill", "Add doctor", "Delete patient", "Delete doctor" };
    while (true) {
        std::cout << "\n== " << user.getName() << " (" << user.role() << ") ==\n";
        for (int c = 1; c <= 10; ++c)
            if (user.allows(c)) std::cout << c << ". " << menu[c - 1] << '\n';
        int choice = Input::number("0. Logout\nChoice: ", 0, 10);
        if (choice == 0) return;
        if (!user.allows(choice)) { std::cout << "Not allowed.\n"; continue; }
        handle(choice);
        save();
    }
}
void Hospital::run() {
    load();
    while (true) {
        int id = Input::number("\nUser ID (0 to exit): ", 0, 1000000);
        if (id == 0) return;
        std::string pw = Input::text("Password: ");
        const Person* u = people_.find(id);
        // Patients allow no options, so they cannot log in.
        if (u && u->allows(1) && u->checkPassword(pw)) session(*u);
        else std::cout << "Wrong ID or password.\n";
    }
}
