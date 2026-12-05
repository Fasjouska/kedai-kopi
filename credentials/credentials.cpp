#include "credentials.h"
#include "../utils/utils.h"

#include <fstream>
#include <iostream>

using namespace std;

string currentUsername;
string currentRole;
string currentName;

void ensureUsersFile()
{
    ensureFileExists(CREDENTIALS_DIR, USERS_FILE);
    ifstream userCheck(USERS_FILE);
    if (userCheck.peek() == ifstream::traits_type::eof())
    {
        ofstream out(USERS_FILE);
        out << "admin|admin123|admin|Administrator\n";
        out << "barista|barista123|barista|Barista Utama\n";
        out << "owner|owner123|owner|Pemilik Kedai\n";
    }
}

vector<User> loadUsers()
{
    vector<User> data;
    ifstream file(USERS_FILE);
    string line;
    while (getline(file, line))
    {
        auto p = split(line);
        if (p.size() >= 4)
            data.push_back({p[0], p[1], p[2], p[3]});
    }
    return data;
}

void saveUsers(const vector<User> &data)
{
    ofstream file(USERS_FILE);
    for (const auto &u : data)
        file << u.username << "|" << u.password << "|" << u.role << "|" << u.name << "\n";
}

bool login()
{
    while (true)
    {
        header("LOGIN PENGGUNA");
        cout << "Masukkan username dan password.\n\n";
        string username = inputText("Username : ");
        string password = inputText("Password : ");

        for (const auto &u : loadUsers())
        {
            if (u.username == username && u.password == password)
            {
                currentUsername = u.username;
                currentRole = u.role;
                currentName = u.name;
                cout << "\nLogin berhasil. Selamat datang, " << currentName << "!\n";
                pauseScreen();
                return true;
            }
        }
        cout << "\nUsername atau password salah.\n";
        cout << "(Jika barista lupa password, hubungi Admin/Owner untuk reset password.)\n";
        int choice = inputInt("1. Coba lagi\n0. Keluar\nPilihan: ");
        if (choice == 0)
            return false;
    }
}

bool isAdminOrOwner()
{
    return currentRole == "admin" || currentRole == "owner";
}

void resetBaristaPasswordMenu()
{
    if (!isAdminOrOwner())
    {
        cout << "Menu hanya dapat diakses admin/owner.\n";
        pauseScreen();
        return;
    }

    while (true)
    {
        header("GANTI / RESET PASSWORD BARISTA");
        auto users = loadUsers();
        vector<size_t> baristaIdx;
        cout << "Daftar akun barista:\n";
        cout << string(60, '-') << "\n";
        for (size_t i = 0; i < users.size(); i++)
        {
            if (users[i].role == "barista")
            {
                baristaIdx.push_back(i);
                cout << baristaIdx.size() << ". Username: " << users[i].username
                     << " | Nama: " << users[i].name << "\n";
            }
        }
        if (baristaIdx.empty())
        {
            cout << "Belum ada akun barista terdaftar.\n";
            pauseScreen();
            return;
        }
        cout << string(60, '-') << "\n";

        int pick = inputInt("Pilih nomor akun barista (0 untuk kembali): ");
        if (pick == 0)
            return;
        if (pick < 1 || pick > static_cast<int>(baristaIdx.size()))
        {
            cout << "Nomor akun tidak valid.\n";
            pauseScreen();
            continue;
        }

        User &target = users[baristaIdx[static_cast<size_t>(pick - 1)]];
        cout << "\nMengganti password untuk: " << target.name << " (" << target.username << ")\n";

        while (true)
        {
            string newPass = inputText("Password baru (0 untuk batal): ");
            if (newPass == "0")
            {
                cout << "Ganti password dibatalkan.\n";
                break;
            }
            if (newPass.empty() || newPass.find('|') != string::npos)
            {
                cout << "Password tidak boleh kosong atau mengandung karakter '|'.\n";
                continue;
            }
            string confirmPass = inputText("Konfirmasi password baru (0 untuk batal): ");
            if (confirmPass == "0")
            {
                cout << "Ganti password dibatalkan.\n";
                break;
            }
            if (newPass != confirmPass)
            {
                cout << "Konfirmasi password tidak cocok. Silakan coba lagi.\n";
                continue;
            }

            target.password = newPass;
            saveUsers(users);
            cout << "\nPassword barista '" << target.username
                 << "' berhasil diganti dan disimpan ke database.\n";
            break;
        }
        pauseScreen();
    }
}
