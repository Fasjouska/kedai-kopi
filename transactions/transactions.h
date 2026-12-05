#ifndef TRANSACTIONS_H
#define TRANSACTIONS_H

#include "../products/products.h"

#include <string>
#include <utility>
#include <vector>

const std::string TRANSACTIONS_DIR = "transactions";
const std::string TRANSACTIONS_FILE = TRANSACTIONS_DIR + "/transactions.txt";

struct Transaction
{
    std::string invoice, date, time, cashier, customer, payment;
    double total;
    std::string orderType;
};

void ensureTransactionsFile();
std::vector<Transaction> loadTransactions();
void recordTransaction(const Transaction &t);
void printReceipt(const Transaction &t, const std::vector<std::pair<Product, int>> &cart,
                  double subtotal, int discountPercent, double discountAmount,
                  double paid, double change);
void createTransaction();
void searchInvoice();
void posMenu();
void reportMenu();

#endif
