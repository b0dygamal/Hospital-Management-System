#ifndef PERSON_H
#define PERSON_H

#include <iostream>
#include <string>

using namespace std;

class Person
{
protected:
    int id;
    string name, phone;

public:
    Person(int i = 0, string n = "", string p = "") : id(i), name(n), phone(p) {}
        
    int getId() { return id; }
    string getName() { return name; }
    void setName(string n) { name = n; }
    void setPhone(string p) { phone = p; }

    virtual ~Person() {}

    virtual void display() = 0;         
    virtual string serialize() = 0;

    friend ostream &operator<<(ostream &out, Person &p)
    {
        p.display();
        return out;
    }   
};

#endif
