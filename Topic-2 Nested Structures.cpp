#include <iostream>
using namespace std;

struct Date {
    int day;
    int month;
    int year;
};

struct EmployeeRecord {
    int empId;
    string name;
    Date joiningDate;
};

int main() {
    EmployeeRecord e1;

    e1.empId = 101;
    e1.name = "Ali";
    e1.joiningDate.day = 15;
    e1.joiningDate.month = 10;
    e1.joiningDate.year = 2026;

    cout << "Employee ID: " << e1.empId << endl;
    cout << "Name: " << e1.name << endl;
    cout << "Joining Date: "
         << e1.joiningDate.day << "/"
         << e1.joiningDate.month << "/"
         << e1.joiningDate.year << endl;

    return 0;
}
