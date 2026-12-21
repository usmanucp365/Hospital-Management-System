#pragma once
#include <string>
// Abstract base for everyone stored by the hospital.
class Person {
private:
    static int count_;
protected:
    int id_;
    std::string name_, password_, info_;   // info: illness or department
public:
    Person(int id, const std::string& name, const std::string& password, const std::string& info);
    Person(const Person&) = delete;
    Person& operator=(const Person&) = delete;
    virtual ~Person();
    int getId() const;
    std::string getName() const;
    std::string getInfo() const;
    void setInfo(const std::string& info);
    bool checkPassword(const std::string& password) const;
    std::string serialize() const;
    static int getCount();
    virtual std::string role() const = 0;
    virtual bool allows(int choice) const;
};
