#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <cstdlib>
using namespace std;

class Employee {
private:
    int empID;
    string name;
    double basicPay;
    double otHours;
    double OT_RATE;

public:
    Employee() {
        OT_RATE = 200;
    }

    Employee(int id, string n, double basic, double ot) {
        empID = id;
        name = n;
        basicPay = basic;
        otHours = ot;
        OT_RATE = 200;
    }

    int getEmpID() { return empID; }
    string getName() { return name; }

    void setOTHours(double ot) {
        if (ot >= 0)
            otHours = ot;
    }

    double calculateGross() {
        return basicPay + (otHours * OT_RATE);
    }

    double calculateTax() {
        double gross = calculateGross();
        if (gross < 20000) return 0;
        else if (gross < 50000) return gross * 0.10;
        else return gross * 0.20;
    }

    double calculateNet() {
        return calculateGross() - calculateTax();
    }

    void displayPayslip() {
        cout << "\n--- Salary Slip ---\n";
        cout << "EmpID: " << empID << endl;
        cout << "Name: " << name << endl;
        cout << "Basic Pay: " << basicPay << endl;
        cout << "OT Hours: " << otHours << endl;
        cout << "Gross Pay: " << calculateGross() << endl;
        cout << "Tax: " << calculateTax() << endl;
        cout << "Net Pay: " << calculateNet() << endl;
    }

    string toFileString() {
        stringstream ss;
        ss << empID << "," << name << "," << basicPay << "," << otHours;
        return ss.str();
    }
};

class PayrollSystem {
private:
    vector<Employee> employees;
    string filename;

public:
    PayrollSystem() {
        filename = "employees.txt";
    }

    void loadFromFile() {
        ifstream file(filename.c_str());
        if (!file) return;

        employees.clear();

        string line;
        while (getline(file, line)) {
            stringstream ss(line);
            string temp;

            int id;
            string name;
            double basic, ot;

            getline(ss, temp, ','); id = atoi(temp.c_str());
            getline(ss, name, ',');
            getline(ss, temp, ','); basic = atof(temp.c_str());
            getline(ss, temp, ','); ot = atof(temp.c_str());

            employees.push_back(Employee(id, name, basic, ot));
        }
        file.close();
    }

    void saveToFile() {
        ofstream file(filename.c_str());
        int i;
        for (i = 0; i < employees.size(); i++) {
            file << employees[i].toFileString() << endl;
        }
        file.close();
    }

    bool isDuplicate(int id) {
        int i;
        for (i = 0; i < employees.size(); i++) {
            if (employees[i].getEmpID() == id)
                return true;
        }
        return false;
    }

    void addEmployee() {
        int id;
        double basic, ot;
        string name;

        cout << "Enter EmpID: ";
        cin >> id;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input!\n";
            return;
        }

        if (isDuplicate(id)) {
            cout << "EmpID already exists!\n";
            return;
        }

        cin.ignore();
        cout << "Enter Name: ";
        getline(cin, name);

        cout << "Enter Basic Pay: ";
        cin >> basic;

        cout << "Enter OT Hours: ";
        cin >> ot;

        if (cin.fail() || basic < 0 || ot < 0) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input!\n";
            return;
        }

        employees.push_back(Employee(id, name, basic, ot));
        saveToFile();

        cout << "Employee added successfully!\n";
    }

    void updateOT() {
        int id;
        cout << "Enter EmpID: ";
        cin >> id;

        int i;
        for (i = 0; i < employees.size(); i++) {
            if (employees[i].getEmpID() == id) {
                double ot;
                cout << "Enter new OT hours: ";
                cin >> ot;

                if (cin.fail() || ot < 0) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Invalid OT!\n";
                    return;
                }

                employees[i].setOTHours(ot);
                saveToFile();
                cout << "Updated successfully!\n";
                return;
            }
        }
        cout << "Employee not found!\n";
    }

    void generatePayslip() {
        if (employees.empty()) {
            cout << "No employees available!\n";
            return;
        }

        int id;
        cout << "Enter EmpID: ";
        cin >> id;

        int i;
        for (i = 0; i < employees.size(); i++) {
            if (employees[i].getEmpID() == id) {
                employees[i].displayPayslip();
                return;
            }
        }
        cout << "Employee not found!\n";
    }

    void totalPayout() {
        if (employees.empty()) {
            cout << "No data available!\n";
            return;
        }

        double total = 0;
        int i;
        for (i = 0; i < employees.size(); i++) {
            total += employees[i].calculateNet();
        }
        cout << "Total Salary Payout: " << total << endl;
    }

    void highestPaid() {
        if (employees.empty()) {
            cout << "No employees available!\n";
            return;
        }

        Employee maxEmp = employees[0];

        int i;
        for (i = 1; i < employees.size(); i++) {
            if (employees[i].calculateNet() > maxEmp.calculateNet()) {
                maxEmp = employees[i];
            }
        }

        cout << "\nHighest Paid Employee:\n";
        maxEmp.displayPayslip();
    }

    void menu() {
        int choice;
        do {
            cout << "\n--- Payroll System ---\n";
            cout << "1. Add Employee\n";
            cout << "2. Update OT\n";
            cout << "3. Generate Payslip\n";
            cout << "4. Total Payout\n";
            cout << "5. Highest Paid Employee\n";
            cout << "6. Exit\n";
            cout << "Enter choice: ";
            cin >> choice;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Invalid input!\n";
                continue;
            }

            switch (choice) {
                case 1: addEmployee(); break;
                case 2: updateOT(); break;
                case 3: generatePayslip(); break;
                case 4: totalPayout(); break;
                case 5: highestPaid(); break;
                case 6: cout << "Exiting...\n"; break;
                default: cout << "Invalid choice!\n";
            }
        } while (choice != 6);
    }
};

int main() {
    PayrollSystem ps;
    ps.loadFromFile();
    ps.menu();
    return 0;
}
