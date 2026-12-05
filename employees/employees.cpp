#include "employees.h"
#include "../credentials/credentials.h"
#include "../utils/utils.h"

#include <algorithm>
#include <fstream>
#include <iostream>

using namespace std;

void ensureEmployeesFile()
{
    ensureFileExists(EMPLOYEES_DIR, EMPLOYEES_FILE);
}

vector<Employee> loadEmployees()
{
    vector<Employee> data;
    ifstream file(EMPLOYEES_FILE);
    string line;
    while (getline(file, line))
    {
        auto p = split(line);
        if (p.size() >= 4)
        {
            try
            {
                data.push_back({stoi(p[0]), p[1], p[2], p[3]});
            }
            catch (...)
            {
            }
        }
    }
    return data;
}

void saveEmployees(const vector<Employee> &data)
{
    ofstream file(EMPLOYEES_FILE);
    for (const auto &x : data)
        file << x.id << "|" << x.name << "|" << x.position << "|" << x.phone << "\n";
}

void employeeMenu()
{
    if (!isAdminOrOwner())
    {
        cout << "Menu hanya dapat diakses admin/owner.\n";
        pauseScreen();
        return;
    }
    while (true)
    {
        header("DATA KARYAWAN");
        auto data = loadEmployees();
        cout << "1. Tampilkan karyawan\n2. Tambah karyawan\n3. Edit karyawan\n4. Hapus karyawan\n0. Kembali\n";
        int c = inputInt("Pilihan: ");
        if (c == 0)
            return;
        if (c == 1)
        {
            for (const auto &x : data)
                cout << x.id << ". " << x.name << " | " << x.position << " | " << x.phone << "\n";
            if (data.empty())
                cout << "Belum ada data karyawan.\n";
        }
        else if (c == 2)
        {
            Employee x;
            x.id = 1;
            for (const auto &a : data)
                x.id = max(x.id, a.id + 1);
            x.name = inputText("Nama (0 untuk batal): ");
            if (x.name == "0")
            {
                cout << "Tambah karyawan dibatalkan.\n";
                pauseScreen();
                continue;
            }
            x.position = inputText("Jabatan (0 untuk batal): ");
            if (x.position == "0")
            {
                cout << "Tambah karyawan dibatalkan.\n";
                pauseScreen();
                continue;
            }
            x.phone = inputText("Nomor telepon (0 untuk batal): ");
            if (x.phone == "0")
            {
                cout << "Tambah karyawan dibatalkan.\n";
                pauseScreen();
                continue;
            }
            if (x.name.empty() || x.position.empty() || x.phone.empty())
            {
                cout << "Nama, jabatan, dan nomor telepon wajib diisi. Data tidak disimpan.\n";
                pauseScreen();
                continue;
            }
            data.push_back(x);
            saveEmployees(data);
            cout << "Karyawan berhasil ditambahkan.\n";
        }
        else if (c == 3)
        {
            for (const auto &x : data)
                cout << x.id << ". " << x.name << " | " << x.position << " | " << x.phone << "\n";
            int id = inputInt("ID karyawan yang diedit (0 untuk batal): ");
            if (id == 0)
            {
                cout << "Edit karyawan dibatalkan.\n";
                pauseScreen();
                continue;
            }
            bool found = false;
            bool canceled = false;
            for (auto &x : data)
                if (x.id == id)
                {
                    found = true;
                    cout << "(Tekan ENTER = tidak diubah, ketik 0 = batal)\n";
                    string newName = inputText("Nama baru [" + x.name + "]: ");
                    if (newName == "0")
                    {
                        canceled = true;
                        break;
                    }
                    string newPos = inputText("Jabatan baru [" + x.position + "]: ");
                    if (newPos == "0")
                    {
                        canceled = true;
                        break;
                    }
                    string newPhone = inputText("Nomor telepon baru [" + x.phone + "]: ");
                    if (newPhone == "0")
                    {
                        canceled = true;
                        break;
                    }
                    if (!newName.empty())
                        x.name = newName;
                    if (!newPos.empty())
                        x.position = newPos;
                    if (!newPhone.empty())
                        x.phone = newPhone;
                    break;
                }
            if (canceled)
                cout << "Edit karyawan dibatalkan.\n";
            else if (found)
            {
                saveEmployees(data);
                cout << "Data diperbarui.\n";
            }
            else
                cout << "Karyawan tidak ditemukan.\n";
        }
        else if (c == 4)
        {
            for (const auto &x : data)
                cout << x.id << ". " << x.name << " | " << x.position << " | " << x.phone << "\n";
            int id = inputInt("ID karyawan yang dihapus (0 untuk batal): ");
            if (id == 0)
            {
                cout << "Hapus karyawan dibatalkan.\n";
                pauseScreen();
                continue;
            }
            auto it = find_if(data.begin(), data.end(),
                              [id](const Employee &x)
                              { return x.id == id; });
            if (it == data.end())
                cout << "Karyawan tidak ditemukan.\n";
            else
            {
                int confirm = inputInt("Yakin hapus \"" + it->name + "\"? (1. Ya / 0. Batal): ");
                if (confirm == 1)
                {
                    data.erase(it);
                    saveEmployees(data);
                    cout << "Data dihapus.\n";
                }
                else
                    cout << "Hapus karyawan dibatalkan.\n";
            }
        }
        else
            cout << "Pilihan tidak tersedia.\n";
        pauseScreen();
    }
}
