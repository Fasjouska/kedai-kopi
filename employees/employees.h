#ifndef EMPLOYEES_H
#define EMPLOYEES_H

#include <string>
#include <vector>

const std::string EMPLOYEES_DIR = "employees";
const std::string EMPLOYEES_FILE = EMPLOYEES_DIR + "/employees.txt";

struct Employee
{
    int id;
    std::string name, position, phone;
};

void ensureEmployeesFile();
std::vector<Employee> loadEmployees();
void saveEmployees(const std::vector<Employee> &data);
void employeeMenu();

#endif
