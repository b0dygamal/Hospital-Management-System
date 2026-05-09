#include <iostream>
#include "storage.h"

using namespace std;

void displayMenu()
{
    cout << "\n========== Hospital Management System =========\n";
    cout << "1 - Create Person\n";
    cout << "2 - Update Person\n";
    cout << "3 - Display All\n";
    cout << "4 - Delete Person\n";
    cout << "5 - Search by ID\n";
    cout << "0 - Exit\n";
    cout << "==============================================\n";
}

int main()
{
    Storage storage;
    storage.loadAll();
    int op;
    char type;

    while (true)
    {
        try
        {
            displayMenu();
            cout << "Choose: ";
            if (!(cin >> op))
            {
                throw runtime_error("Invalid input! Please enter a number.");
            }

            if (op == 0)
                break;

            if (op < 1 || op > 5)
                throw runtime_error("Invalid option! Please choose 0-5.");

            cout << "p-Patient  d-Doctor: ";
            cin >> type;

            if (op == 1)
            {
                if (type == 'p')
                {
                    Patient *p = new Patient();
                    cin >> *p;
                    storage.addPerson(p);
                }
                else if (type == 'd')
                {
                    Doctor *d = new Doctor();
                    cin >> *d;
                    storage.addPerson(d);
                }
                else
                {
                    throw runtime_error("Invalid type! Enter 'p' or 'd'.");
                }
                storage.saveAll();
                cout << ">> Successfully Added!\n";
            }
            else if (op == 3)
            {
                cout << "\n--- All Records ---\n";
                bool found = false;
                for (int i = 0; i < storage.getCount(); i++)
                {
                    if ((type == 'p' && dynamic_cast<Patient *>(storage.getPerson(i))) ||
                        (type == 'd' && dynamic_cast<Doctor *>(storage.getPerson(i))))
                    {
                        cout << *storage.getPerson(i);
                        found = true;
                    }
                }
                if (!found)
                    cout << "No records found!\n";
            }
            else if (op == 5)
            {
                cout << "Enter ID: ";
                int sid;
                cin >> sid;
                Person *p = storage.findPerson(sid);
                if (p)
                    cout << *p;
                else
                    cout << "Person not found!\n";
            }
            else if (op == 2)
            {
                cout << "Enter ID: ";
                int sid;
                cin >> sid;
                Person *p = storage.findPerson(sid);
                if (p)
                {
                    string n, ph;
                    cout << "New Name: ";
                    cin >> n;
                    p->setName(n);
                    cout << "New Phone: ";
                    cin >> ph;
                    p->setPhone(ph);

                    if (Patient *pt = dynamic_cast<Patient *>(p))
                    {
                        int a;
                        char g;
                        cout << "New Age: ";
                        cin >> a;
                        pt->setAge(a);
                        cout << "New Gender: ";
                        cin >> g;
                        pt->setGender(g);
                    }
                    else if (Doctor *d = dynamic_cast<Doctor *>(p))
                    {
                        string s;
                        cout << "New Spec: ";
                        cin >> s;
                        d->setSpec(s);
                    }
                    storage.saveAll();
                    cout << ">> Successfully Updated!\n";
                }
                else
                {
                    cout << "Person not found!\n";
                }
            }
            else if (op == 4)
            {
                cout << "Enter ID: ";
                int sid;
                cin >> sid;
                if (storage.deletePerson(sid))
                {
                    storage.saveAll();
                    cout << ">> Successfully Deleted!\n";
                }
                else
                {
                    cout << "Person not found!\n";
                }
            }
        }
        catch (const exception &e)
        {
            cout << "\n❌ Error: " << e.what() << endl;
            cin.clear();
            cin.ignore(1000, '\n');
        }
    }

    cout << "\nThank you for using Hospital Management System!\n";
    return 0;
}
