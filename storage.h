#ifndef STORAGE_H
#define STORAGE_H

#include "person.h"
#include "patient.h"
#include "doctor.h"
#include <fstream>
#include <sstream>
#include <stdexcept>

const int MAX = 100;
const string FILE_NAME = "hospital.txt";

class Storage
{
private:
    Person *persons[MAX];
    int p_count;

public:
    Storage() : p_count(0) {}

    int getCount() { return p_count; }
    Person* getPerson(int index) { return persons[index]; }

    bool addPerson(Person *person)
    {
        if (p_count >= MAX)
            throw runtime_error("Storage full!");
        persons[p_count++] = person;
        return true;
    }

    bool deletePerson(int id)
    {
        for (int i = 0; i < p_count; i++)
        {
            if (persons[i]->getId() == id)
            {
                delete persons[i];
                for (int j = i; j < p_count - 1; j++)
                    persons[j] = persons[j + 1];
                p_count--;
                return true;
            }
        }
        return false;
    }

    Person* findPerson(int id)
    {
        for (int i = 0; i < p_count; i++)
            if (persons[i]->getId() == id)
                return persons[i];
        return nullptr;
    }

    void saveAll()
    {
        ofstream f(FILE_NAME);
        for (int i = 0; i < p_count; i++)
            f << persons[i]->serialize() << "\n";
    }

    void loadAll()
    {
        ifstream f(FILE_NAME);
        if (!f)
            return;
        string line;
        while (getline(f, line) && p_count < MAX)
        {
            stringstream ss(line);
            string parts[10];
            string tok;
            int np = 0;
            while (getline(ss, tok, ',') && np < 10)
                parts[np++] = tok;

            if (parts[0] == "P" && np >= 6)
                persons[p_count++] = new Patient(stoi(parts[1]), parts[2], parts[5], 
                                                 stoi(parts[3]), parts[4][0]);
            else if (parts[0] == "D" && np >= 5)
                persons[p_count++] = new Doctor(stoi(parts[1]), parts[2], parts[4], parts[3]);
        }
    }

    ~Storage()
    {
        for (int i = 0; i < p_count; i++)
            delete persons[i];
    }
};

#endif
