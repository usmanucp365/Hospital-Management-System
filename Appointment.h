#pragma once
#include <iostream>
#include <string>
// Links one patient with one doctor at a date and hour.
class Appointment {
private:
    int id_, patientId_, doctorId_, hour_;
    std::string date_;
public:
    Appointment();
    Appointment(int id, int patientId, int doctorId, const std::string& date, int hour);
    int getId() const;
    int getPatientId() const;
    int getDoctorId() const;
    bool operator==(const Appointment& other) const;   // same doctor slot
    friend std::ostream& operator<<(std::ostream& out, const Appointment& a);
    friend std::istream& operator>>(std::istream& in, Appointment& a);
};
