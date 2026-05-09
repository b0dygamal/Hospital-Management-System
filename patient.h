#ifndef PATIENT_H
#define PATIENT_H

#include "person.h"
#include <string>

using namespace std;

class Patient : public Person
{
private:
    int age;
    char gender;

public:
    Patient(int i = 0, string n = "", string p = "", int a = 0, char g = 'M')
        : Person(i, n, p), age(a), gender(g) {}

    void setAge(int a) { age = a; }
    void setGender(char g) { gender = g; }
    int getAge() { return age; }
    char getGender() { return gender; }

    void display() override
    {
        cout << "[Patient] ID:" << id << " Name:" << name << " Age:" << age 
             << " Gender:" << gender << " Phone:" << phone << endl;
    }

    string serialize() override
    {
        return "P," + to_string(id) + "," + name + "," + to_string(age) + "," + gender + "," + phone;
    }

    friend istream &operator>>(istream &in, Patient &p)
    {
        cout << "ID: ";
        in >> p.id;
        cout << "Name: ";
        in >> p.name;
        cout << "Age: ";
        in >> p.age;
        cout << "Gender (M/F): ";
        in >> p.gender;
        cout << "Phone: ";
        in >> p.phone;
        return in;      
    }
};

#endif
