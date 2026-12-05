#ifndef CASHFLOW_H
#define CASHFLOW_H

#include <string>
#include <vector>

const std::string CASHFLOW_DIR = "cashflow";
const std::string CASHFLOW_FILE = CASHFLOW_DIR + "/cashflow.txt";

struct Cashflow
{
    std::string date, type, description;
    double amount;
};

void ensureCashflowFile();
std::vector<Cashflow> loadCashflow();
void addCashflow(const std::string &type, const std::string &description, double amount);
void cashflowMenu();

#endif
