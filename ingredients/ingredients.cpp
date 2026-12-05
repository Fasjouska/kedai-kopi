#include "ingredients.h"
#include "../credentials/credentials.h"
#include "../utils/utils.h"

#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>

using namespace std;

void ensureIngredientsFile()
{
    ensureFileExists(INGREDIENTS_DIR, INGREDIENTS_FILE);
}

vector<Ingredient> loadIngredients()
{
    vector<Ingredient> data;
    ifstream file(INGREDIENTS_FILE);
    string line;
    while (getline(file, line))
    {
        auto p = split(line);
        if (p.size() >= 5)
        {
            try
            {
                data.push_back({stoi(p[0]), p[1], p[2], stod(p[3]), stod(p[4])});
            }
            catch (...)
            {
            }
        }
    }
    return data;
}

void saveIngredients(const vector<Ingredient> &data)
{
    ofstream file(INGREDIENTS_FILE);
    for (const auto &x : data)
        file << x.id << "|" << x.name << "|" << x.unit << "|"
             << x.stock << "|" << x.minimum << "\n";
}

void showIngredients()
{
    auto data = loadIngredients();
    cout << left << setw(6) << "ID" << setw(25) << "Bahan Baku"
         << setw(14) << "Satuan" << setw(14) << "Stok" << "Minimum\n";
    cout << string(72, '-') << "\n";
    for (const auto &x : data)
    {
        cout << left << setw(6) << x.id << setw(25) << x.name.substr(0, 23)
             << setw(14) << x.unit << setw(14) << x.stock << x.minimum;
        if (x.stock <= x.minimum)
            cout << "  [STOK MENIPIS]";
        cout << "\n";
    }
    if (data.empty())
        cout << "Belum ada data bahan baku.\n";
}

void ingredientMenu()
{
    while (true)
    {
        header("MANAJEMEN INVENTARIS / BAHAN BAKU");
        cout << "1. Tampilkan bahan baku\n2. Tambah bahan baku\n3. Stok masuk\n4. Stok keluar\n5. Stok opname / ubah stok\n0. Kembali\n";
        int c = inputInt("Pilihan: ");
        if (c == 0)
            return;
        auto data = loadIngredients();

        if (c == 1)
        {
            showIngredients();
        }
        else if (c >= 2 && c <= 5)
        {
            if (!isAdminOrOwner())
            {
                cout << "Menu ini hanya untuk admin/owner.\n";
                pauseScreen();
                continue;
            }

            if (c == 2)
            {
                Ingredient n;
                n.id = 1;
                for (const auto &a : data)
                    n.id = max(n.id, a.id + 1);
                cout << "(Ketik 0 untuk batal, khusus stok/minimum ketik -1 untuk batal)\n";
                n.name = inputText("Nama bahan (0 untuk batal): ");
                if (n.name == "0")
                {
                    cout << "Tambah bahan baku dibatalkan.\n";
                    pauseScreen();
                    continue;
                }
                n.unit = inputText("Satuan (kg/liter/pcs, 0 untuk batal): ");
                if (n.unit == "0")
                {
                    cout << "Tambah bahan baku dibatalkan.\n";
                    pauseScreen();
                    continue;
                }
                n.stock = inputDouble("Stok awal (-1 untuk batal): ", true);
                if (n.stock == -1)
                {
                    cout << "Tambah bahan baku dibatalkan.\n";
                    pauseScreen();
                    continue;
                }
                n.minimum = inputDouble("Batas minimum stok (-1 untuk batal): ", true);
                if (n.minimum == -1)
                {
                    cout << "Tambah bahan baku dibatalkan.\n";
                    pauseScreen();
                    continue;
                }
                if (n.name.empty() || n.unit.empty())
                {
                    cout << "Nama dan satuan wajib diisi. Data tidak disimpan.\n";
                }
                else
                {
                    data.push_back(n);
                    saveIngredients(data);
                    cout << "Bahan baku berhasil ditambahkan.\n";
                }
            }
            else
            {
                showIngredients();
                int id = inputInt("\nMasukkan ID bahan baku (0 untuk batal): ");
                if (id == 0)
                {
                    cout << "Aksi dibatalkan.\n";
                    pauseScreen();
                    continue;
                }
                bool found = false;
                bool updated = false;
                for (auto &x : data)
                {
                    if (x.id == id)
                    {
                        found = true;
                        if (c == 3)
                        {
                            double amount = inputDouble("Jumlah stok masuk (0 untuk batal): ");
                            if (amount == 0)
                                cout << "Stok masuk dibatalkan.\n";
                            else
                            {
                                x.stock += amount;
                                updated = true;
                                cout << "Stok berhasil ditambahkan.\n";
                            }
                        }
                        else if (c == 4)
                        {
                            double amount = inputDouble("Jumlah stok keluar (0 untuk batal): ");
                            if (amount == 0)
                                cout << "Stok keluar dibatalkan.\n";
                            else if (amount > x.stock)
                                cout << "Stok tidak mencukupi.\n";
                            else
                            {
                                x.stock -= amount;
                                updated = true;
                                cout << "Stok berhasil dikurangi.\n";
                            }
                        }
                        else
                        {
                            double actual = inputDouble("Masukkan jumlah stok aktual (-1 untuk batal): ", true);
                            if (actual == -1)
                                cout << "Ubah stok dibatalkan.\n";
                            else
                            {
                                x.stock = actual;
                                updated = true;
                                cout << "Stok berhasil diperbarui.\n";
                            }
                        }
                        break;
                    }
                }
                if (!found)
                    cout << "ID bahan baku tidak ditemukan.\n";
                else if (updated)
                    saveIngredients(data);
            }
        }
        else
        {
            cout << "Pilihan tidak tersedia.\n";
        }
        pauseScreen();
    }
}
