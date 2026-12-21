#include "Appointment.h"
#include "Input.h"
#include <stdexcept>
Appointment::Appointment() : id_(0), patientId_(0), doctorId_(0), hour_(0) {}
Appointment::Appointment(int id, int patientId, int doctorId, const std::string& date, int hour)
    : id_(id), patientId_(patientId), doctorId_(doctorId), hour_(hour), date_(date) {}
int Appointment::getId() const { return id_; }
int Appointment::getPatientId() const { return patientId_; }
int Appointment::getDoctorId() const { return doctorId_; }
bool Appointment::operator==(const Appointment& o) const {
    return doctorId_ == o.doctorId_ && date_ == o.date_ && hour_ == o.hour_;
}
std::ostream& operator<<(std::ostream& out, const Appointment& a) {
    return out << a.id_ << '|' << a.patientId_ << '|' << a.doctorId_ << '|' << a.date_ << '|' << a.hour_;
}
std::istream& operator>>(std::istream& in, Appointment& a) {
    std::string line;
    if (std::getline(in, line)) {
        auto p = Input::split(line, '|');
        if (p.size() != 5) throw std::runtime_error("Bad appointment record");
        a = Appointment(std::stoi(p[0]), std::stoi(p[1]), std::stoi(p[2]), p[3], std::stoi(p[4]));
    }
    return in;
}
