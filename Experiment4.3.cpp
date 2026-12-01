#include <iostream>
#include <string>
using namespace std;

class Employee {
protected:
    int empId;
    string name;
    float baseSalary;

public:
    Employee(int id = 0, string n = "Unknown", float salary = 0) {
        empId = id;
        name = n;
        baseSalary = salary;
    }

    virtual float calculateSalary() = 0;
    virtual void displayInfo() = 0;

    void setBaseSalary(float salary) {
        this->baseSalary = salary;
    }

    Employee& setEmpId(int id) {
        this->empId = id;
        return *this;
    }

    Employee& setName(string n) {
        this->name = n;
        return *this;
    }
};

class PermanentEmployee : public Employee {
private:
    float bonus;
    float allowances;

public:
    PermanentEmployee(int id, string n, float salary, float b, float a)
        : Employee(id, n, salary) {
        bonus = b;
        allowances = a;
    }

    float calculateSalary() override {
        return baseSalary + bonus + allowances;
    }

    void displayInfo() override {
        cout << "--- Permanent Employee ---" << endl;
        cout << "ID: " << empId << endl;
        cout << "Name: " << name << endl;
        cout << "Base Salary: " << baseSalary << endl;
        cout << "Bonus: " << bonus << endl;
        cout << "Allowances: " << allowances << endl;
        cout << "Total Salary: " << calculateSalary() << endl;
    }
};

class ContractEmployee : public Employee {
private:
    float contractDuration;
    float hourlyRate;
    int hoursWorked;

public:
    ContractEmployee(int id, string n, float salary, int duration,
                     float rate, int hours)
        : Employee(id, n, salary) {
        contractDuration = duration;
        hourlyRate = rate;
        hoursWorked = hours;
    }

    float calculateSalary() override {
        return baseSalary + (hourlyRate * hoursWorked);
    }

    void displayInfo() override {
        cout << "--- Contract Employee ---" << endl;
        cout << "ID: " << empId << endl;
        cout << "Name: " << name << endl;
        cout << "Contract Duration: " << contractDuration << " months" << endl;
        cout << "Hourly Rate: " << hourlyRate << endl;
        cout << "Hours Worked: " << hoursWorked << endl;
        cout << "Total Salary: " << calculateSalary() << endl;
    }
};

void demonstratePointer() {
    cout << "\n--- Pointer to Objects ---" << endl;

    PermanentEmployee perm1(101, "John Doe", 55000, 10000, 5000);

    ContractEmployee emp2(102, "Jane Smith", 0, 600, 200, 160);

    PermanentEmployee* ptr1 = &perm1;
    ptr1->displayInfo();

    Employee* employees[2];

    employees[0] = new PermanentEmployee(103, "Bob Johnson", 60000, 15000, 7000);

    employees[1] = new ContractEmployee(104, "Alice Brown", 0, 3, 250, 160);

    for (int i = 0; i < 2; i++) {
        employees[i]->displayInfo();
        delete employees[i];
    }
}

void demonstrateThisPointer() {
    cout << "\n--- this Pointer and Method Chaining ---" << endl;

    PermanentEmployee emp(105, "David Miller", 55000, 12000, 6000);

    emp.setName("Charles Wilson")
       .setBaseSalary(60000);

    emp.displayInfo();
}

int main() {
    PermanentEmployee perm(1001, "David Miller", 55000, 12000, 6000);

    ContractEmployee contract(1002, "Sarah Johnson", 0, 4, 180, 160);

    perm.displayInfo();

    cout << endl;

    contract.displayInfo();

    demonstratePointer();

    demonstrateThisPointer();

    return 0;
}
