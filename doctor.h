#ifndef DOCTOR_H
#define DOCTOR_H

#include "person.h"
#include <string>

using namespace std;

class Doctor : public Person
{
private:
    string spec;

public:
    Doctor(int i = 0, string n = "", string p = "", string s = "")
        : Person(i, n, p), spec(s) {}

    void setSpec(string s) { spec = s; }
    string getSpec() { return spec; }

    void display() override
    {
        cout << "[Doctor] ID:" << id << " Name:" << name << " Spec:" << spec 
             << " Phone:" << phone << endl;
    }

    string serialize() override
    {
        return "D," + to_string(id) + "," + name + "," + spec + "," + phone;
    }

    friend istream &operator>>(istream &in, Doctor &d)
    {
        cout << "ID: ";
        in >> d.id;
        cout << "Name: ";
        in >> d.name;
        cout << "Spec: ";
        in >> d.spec;
        cout << "Phone: ";
        in >> d.phone;
        return in;
    }
};

#endif
