#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

struct Patient {
    int id;
    string name;
    int age;
    string illness;
    Patient* next;
};

class Hospital {
private:
    Patient* head;

public:
    Hospital() { head = NULL; }

    void registerPatient(int id, string name, int age, string illness) {
        Patient* newPatient = new Patient();
        newPatient->id = id;
        newPatient->name = name;
        newPatient->age = age;
        newPatient->illness = illness;
        newPatient->next = NULL;

        if (head == NULL) {
            head = newPatient;
        } else {
            Patient* temp = head;
            while (temp->next != NULL) {
                temp = temp->next;
            }
            temp->next = newPatient;
        }
        cout << "\nPatient Registered Successfully!\n";
    }

    void displayPatients() {
        if (head == NULL) {
            cout << "\nNo patients currently in the hospital.\n";
            return;
        }

        cout << "\n--- Current Patient List ---\n";
        cout << left << setw(10) << "ID" 
             << setw(20) << "Name" 
             << setw(10) << "Age" 
             << "Illness" << endl;

        Patient* temp = head;
        while (temp != NULL) {
            cout << left << setw(10) << temp->id 
                 << setw(20) << temp->name 
                 << setw(10) << temp->age 
                 << temp->illness << endl;
            temp = temp->next;
        }
    }

    void dischargePatient(int id) {
        if (head == NULL) return;

        if (head->id == id) {
            Patient* temp = head;
            head = head->next;
            delete temp;
            cout << "\nPatient with ID " << id << " discharged.\n";
            return;
        }

        Patient* current = head;
        Patient* prev = NULL;

        while (current != NULL && current->id != id) {
            prev = current;
            current = current->next;
        }

        if (current == NULL) {
            cout << "\nPatient ID not found.\n";
            return;
        }

        prev->next = current->next;
        delete current;
        cout << "\nPatient with ID " << id << " discharged.\n";
    }
};

int main() {
    Hospital hms;
    int choice, id, age;
    string name, illness;

    do {
        cout << "\n=== Hospital Management System ===";
        cout << "\n1. Register Patient";
        cout << "\n2. Display All Patients";
        cout << "\n3. Discharge Patient";
        cout << "\n4. Exit";
        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter ID: ";
                cin >> id;
                cout << "Enter Name: ";
                cin.ignore();
                getline(cin, name);
                cout << "Enter Age: ";
                cin >> age;
                cout << "Enter Illness: ";
                cin.ignore();
                getline(cin, illness);
                hms.registerPatient(id, name, age, illness);
                break;

            case 2:
                hms.displayPatients();
                break;

            case 3:
                cout << "Enter Patient ID to discharge: ";
                cin >> id;
                hms.dischargePatient(id);
                break;

            case 4:
                cout << "Exiting system...";
                break;

            default:
                cout << "Invalid choice!";
        }
    } while (choice != 4);

    return 0;
}

