#include "cashflow.h"
#include "../credentials/credentials.h"
#include "../utils/utils.h"

#include <fstream>
#include <iomanip>
#include <iostream>

using namespace std;

void ensureCashflowFile()
{
    ensureFileExists(CASHFLOW_DIR, CASHFLOW_FILE);
}

vector<Cashflow> loadCashflow()
{
    vector<Cashflow> data;
    ifstream file(CASHFLOW_FILE);
    string line;
    while (getline(file, line))
    {
        auto p = split(line);
        if (p.size() >= 4)
        {
            try
            {
                data.push_back({p[0], p[1], p[2], stod(p[3])});
            }
            catch (...)
            {
            }
        }
    }
    return data;
}

void addCashflow(const string &type, const string &description, double amount)
{
    ofstream file(CASHFLOW_FILE, ios::app);
    file << fixed << setprecision(0);
    file << todayDate() << "|" << type << "|" << description << "|" << amount << "\n";
}

void cashflowMenu()
{
    if (!isAdminOrOwner())
    {
        cout << "Menu hanya dapat diakses admin/owner.\n";
        pauseScreen();
        return;
    }
    while (true)
    {
        header("MANAJEMEN CASHFLOW");
        cout << "1. Catat pengeluaran\n2. Lihat seluruh cashflow\n0. Kembali\n";
        int c = inputInt("Pilihan: ");
        if (c == 0)
            return;
        if (c == 1)
        {
            string desc = inputText("Keterangan pengeluaran (0 untuk batal): ");
            if (desc == "0")
            {
                cout << "Catat pengeluaran dibatalkan.\n";
                pauseScreen();
                continue;
            }
            double amount = inputDouble("Jumlah pengeluaran (0 untuk batal): Rp ");
            if (amount == 0)
            {
                cout << "Catat pengeluaran dibatalkan.\n";
                pauseScreen();
                continue;
            }
            addCashflow("Pengeluaran", desc, amount);
            cout << "Pengeluaran berhasil dicatat.\n";
        }
        else if (c == 2)
        {
            auto data = loadCashflow();
            double income = 0, expense = 0;
            cout << "\nSELURUH RIWAYAT CASHFLOW\n";
            cout << string(72, '-') << "\n";
            for (const auto &x : data)
            {
                cout << x.date << " | " << x.type << " | " << x.description
                     << " | " << rupiah(x.amount) << "\n";
                if (x.type == "Pemasukan")
                    income += x.amount;
                else if (x.type == "Pengeluaran")
                    expense += x.amount;
            }
            if (data.empty())
                cout << "Belum ada data cashflow.\n";
            cout << string(72, '-') << "\n";
            cout << "Total Pemasukan  : " << rupiah(income) << "\n";
            cout << "Total Pengeluaran: " << rupiah(expense) << "\n";
            cout << "Saldo Cashflow   : " << rupiah(income - expense) << "\n";
        }
        else
            cout << "Pilihan tidak tersedia.\n";
        pauseScreen();
    }
}
