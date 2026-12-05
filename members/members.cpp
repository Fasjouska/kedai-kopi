#include "members.h"
#include "../credentials/credentials.h"
#include "../utils/utils.h"

#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>

using namespace std;

void ensureMembersFile()
{
    ensureFileExists(MEMBERS_DIR, MEMBERS_FILE);
}

vector<Member> loadMembers()
{
    vector<Member> data;
    ifstream file(MEMBERS_FILE);
    string line;
    while (getline(file, line))
    {
        auto p = split(line);
        if (p.size() >= 3)
        {
            try
            {
                int visits = (p.size() >= 4) ? stoi(p[3]) : 0;
                double spent = (p.size() >= 5) ? stod(p[4]) : 0.0;
                data.push_back({stoi(p[0]), p[1], p[2], visits, spent});
            }
            catch (...)
            {
            }
        }
    }
    return data;
}

void saveMembers(const vector<Member> &data)
{
    ofstream file(MEMBERS_FILE);
    file << fixed << setprecision(0);
    for (const auto &x : data)
        file << x.id << "|" << x.name << "|" << x.phone << "|"
             << x.visitCount << "|" << x.totalSpent << "\n";
}

int getMemberDiscountPercent(int visitCount)
{
    // Diskon loyalitas member: 1% pada kunjungan pertama, naik 1% per kunjungan, maks 10%
    return min(10, max(1, visitCount + 1));
}

int selectOrRegisterMember(string &outName, int &outDiscountPercent)
{
    while (true)
    {
        cout << "\nJenis pelanggan:\n";
        cout << "1. Pelanggan Umum\n";
        cout << "2. Member (pilih / daftar member baru, diskon 1%-10%)\n";
        cout << "0. Batalkan transaksi\n";
        int choice = inputInt("Pilihan: ");
        if (choice == 0)
            return -1;
        if (choice == 1)
        {
            outName = "Umum";
            outDiscountPercent = 0;
            return 0;
        }
        if (choice != 2)
        {
            cout << "Pilihan tidak valid.\n";
            continue;
        }

        auto data = loadMembers();
        string key = inputText("Cari nama / no. HP member (ketik 0 untuk kembali): ");
        if (key == "0")
            continue;

        vector<Member> matches;
        if (!key.empty())
        {
            for (const auto &m : data)
            {
                if (m.name.find(key) != string::npos || m.phone.find(key) != string::npos)
                    matches.push_back(m);
            }
        }

        if (!matches.empty())
        {
            cout << "\nMember ditemukan:\n";
            cout << string(72, '-') << "\n";
            for (size_t i = 0; i < matches.size(); i++)
            {
                int disc = getMemberDiscountPercent(matches[i].visitCount);
                cout << (i + 1) << ". " << matches[i].name << " | " << matches[i].phone
                     << " | Kunjungan: " << matches[i].visitCount
                     << " | Diskon transaksi ini: " << disc << "%\n";
            }
            cout << string(72, '-') << "\n";
            int pick = inputInt("Pilih nomor member (0 = daftar member baru, -1 = kembali): ");
            if (pick == -1)
                continue;
            if (pick >= 1 && pick <= static_cast<int>(matches.size()))
            {
                const Member &sel = matches[static_cast<size_t>(pick - 1)];
                outName = sel.name + " (Member)";
                outDiscountPercent = getMemberDiscountPercent(sel.visitCount);
                cout << "Member dipilih: " << sel.name << " — Diskon " << outDiscountPercent << "%!\n";
                return sel.id;
            }
            if (pick != 0)
            {
                cout << "Pilihan tidak valid.\n";
                continue;
            }
        }
        else
        {
            int reg = inputInt("Member belum terdaftar. Daftar member baru sekarang? (1. Ya / 0. Kembali): ");
            if (reg != 1)
                continue;
        }

        // Daftar member baru langsung dari POS
        Member baru;
        baru.id = 1;
        for (const auto &a : data)
            baru.id = max(baru.id, a.id + 1);
        baru.name = inputText("Nama member baru (0 untuk batal): ");
        if (baru.name == "0")
            continue;
        baru.phone = inputText("Nomor telepon / WA (0 untuk batal): ");
        if (baru.phone == "0")
            continue;
        if (baru.name.empty() || baru.phone.empty())
        {
            cout << "Nama dan nomor telepon wajib diisi.\n";
            continue;
        }
        baru.visitCount = 0;
        baru.totalSpent = 0.0;
        data.push_back(baru);
        saveMembers(data);

        outName = baru.name + " (Member)";
        outDiscountPercent = getMemberDiscountPercent(baru.visitCount);
        cout << "Member baru '" << baru.name << "' berhasil terdaftar! Diskon transaksi ini: "
             << outDiscountPercent << "%.\n";
        return baru.id;
    }
}

void recordMemberTransaction(int memberId, double amount)
{
    if (memberId <= 0)
        return;
    auto data = loadMembers();
    for (auto &m : data)
    {
        if (m.id == memberId)
        {
            m.visitCount += 1;
            m.totalSpent += amount;
            saveMembers(data);
            return;
        }
    }
}

static void showMembersTable(const vector<Member> &data)
{
    cout << left << setw(6) << "ID" << setw(24) << "Nama Member"
         << setw(16) << "Telepon" << setw(12) << "Kunjungan"
         << setw(10) << "Diskon" << "Total Belanja\n";
    cout << string(82, '-') << "\n";
    for (const auto &x : data)
    {
        int nextDisc = getMemberDiscountPercent(x.visitCount);
        cout << left << setw(6) << x.id << setw(24) << x.name.substr(0, 22)
             << setw(16) << x.phone.substr(0, 14)
             << setw(12) << x.visitCount
             << setw(10) << (to_string(nextDisc) + "%")
             << rupiah(x.totalSpent) << "\n";
    }
    if (data.empty())
        cout << "Belum ada data member.\n";
}

void memberMenu()
{
    while (true)
    {
        header("DATA MEMBER");
        auto data = loadMembers();
        cout << "1. Tampilkan member\n2. Tambah member\n3. Edit member\n4. Cari member\n5. Hapus member\n0. Kembali\n";
        int c = inputInt("Pilihan: ");
        if (c == 0)
            return;
        if (c == 1)
        {
            showMembersTable(data);
        }
        else if (c == 2 && isAdminOrOwner())
        {
            Member x;
            x.id = 1;
            for (const auto &a : data)
                x.id = max(x.id, a.id + 1);
            x.name = inputText("Nama member (0 untuk batal): ");
            if (x.name == "0")
            {
                cout << "Tambah member dibatalkan.\n";
                pauseScreen();
                continue;
            }
            x.phone = inputText("Nomor telepon (0 untuk batal): ");
            if (x.phone == "0")
            {
                cout << "Tambah member dibatalkan.\n";
                pauseScreen();
                continue;
            }
            if (x.name.empty() || x.phone.empty())
            {
                cout << "Nama dan nomor telepon wajib diisi. Data tidak disimpan.\n";
                pauseScreen();
                continue;
            }
            x.visitCount = 0;
            x.totalSpent = 0.0;
            data.push_back(x);
            saveMembers(data);
            cout << "Member berhasil ditambahkan.\n";
        }
        else if (c == 3 && isAdminOrOwner())
        {
            showMembersTable(data);
            if (data.empty())
            {
                pauseScreen();
                continue;
            }
            int id = inputInt("\nID member yang diedit (0 untuk batal): ");
            if (id == 0)
            {
                cout << "Edit member dibatalkan.\n";
                pauseScreen();
                continue;
            }
            bool found = false;
            bool canceled = false;
            for (auto &x : data)
            {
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
                    string newPhone = inputText("Nomor telepon baru [" + x.phone + "]: ");
                    if (newPhone == "0")
                    {
                        canceled = true;
                        break;
                    }
                    if (!newName.empty())
                        x.name = newName;
                    if (!newPhone.empty())
                        x.phone = newPhone;
                    break;
                }
            }
            if (canceled)
                cout << "Edit member dibatalkan.\n";
            else if (found)
            {
                saveMembers(data);
                cout << "Data member berhasil diperbarui.\n";
            }
            else
                cout << "Member tidak ditemukan.\n";
        }
        else if (c == 4)
        {
            string key = inputText("Masukkan nama/nomor telepon: ");
            vector<Member> foundList;
            for (const auto &x : data)
            {
                if (x.name.find(key) != string::npos || x.phone.find(key) != string::npos)
                    foundList.push_back(x);
            }
            if (foundList.empty())
                cout << "Data member tidak ditemukan.\n";
            else
                showMembersTable(foundList);
        }
        else if (c == 5 && isAdminOrOwner())
        {
            showMembersTable(data);
            if (data.empty())
            {
                pauseScreen();
                continue;
            }
            int id = inputInt("\nID member yang dihapus (0 untuk batal): ");
            if (id == 0)
            {
                cout << "Hapus member dibatalkan.\n";
                pauseScreen();
                continue;
            }
            auto it = find_if(data.begin(), data.end(),
                              [id](const Member &x)
                              { return x.id == id; });
            if (it == data.end())
                cout << "Member tidak ditemukan.\n";
            else
            {
                int confirm = inputInt("Yakin hapus \"" + it->name + "\"? (1. Ya / 0. Batal): ");
                if (confirm == 1)
                {
                    data.erase(it);
                    saveMembers(data);
                    cout << "Data member dihapus.\n";
                }
                else
                    cout << "Hapus member dibatalkan.\n";
            }
        }
        else
            cout << "Pilihan tidak tersedia atau hak akses tidak cukup.\n";
        pauseScreen();
    }
}
