#include <cstdlib>
#include <iostream>
#include "cashflow/cashflow.h"
#include "credentials/credentials.h"
#include "employees/employees.h"
#include "ingredients/ingredients.h"
#include "members/members.h"
#include "online_orders/online_orders.h"
#include "products/products.h"
#include "transactions/transactions.h"
#include "utils/utils.h"

using namespace std;

// ============================================================
// MENENGAH COFFEE - POS & INVENTORY MANAGEMENT SYSTEM
// Struktur modular (Header & Implementasi per folder fitur)
// Compile: build.bat  (atau lihat perintah g++ di build.bat)
// ============================================================

void ensureAllFiles()
{
    ensureUsersFile();
    ensureProductsFile();
    ensureIngredientsFile();
    ensureMembersFile();
    ensureEmployeesFile();
    ensureTransactionsFile();
    ensureCashflowFile();
    ensureOnlineOrdersFile();
}

void mainMenu()
{
    while (true)
    {
        header("MENU UTAMA");
        cout << "Login sebagai: " << currentName << " (" << currentRole << ")\n\n";
        cout << "1. Manajemen produk\n";
        cout << "2. Manajemen inventaris bahan baku\n";
        cout << "3. Transaksi POS / kasir (Dine In / Takeaway)\n";
        cout << "4. Pesanan online (GrabFood / GoFood / ShopeeFood)\n";
        cout << "5. Data member\n";
        cout << "6. Data karyawan\n";
        cout << "7. Laporan penjualan\n";
        cout << "8. Manajemen cashflow\n";
        cout << "9. Cari invoice\n";
        cout << "10. Ganti password barista (Admin/Owner)\n";
        cout << "11. Logout\n";
        cout << "0. Keluar program\n";
        int c = inputInt("\nPilih menu: ");

        switch (c)
        {
        case 1:
            productMenu();
            break;
        case 2:
            ingredientMenu();
            break;
        case 3:
            posMenu();
            break;
        case 4:
            onlineOrderMenu();
            break;
        case 5:
            memberMenu();
            break;
        case 6:
            employeeMenu();
            break;
        case 7:
            reportMenu();
            break;
        case 8:
            cashflowMenu();
            break;
        case 9:
            header("PENCARIAN INVOICE");
            searchInvoice();
            pauseScreen();
            break;
        case 10:
            resetBaristaPasswordMenu();
            break;
        case 11:
            return;
        case 0:
            exit(0);
        default:
            cout << "Menu tidak tersedia.\n";
            pauseScreen();
        }
    }
}

int main()
{
    ensureAllFiles();
    while (true)
    {
        if (!login())
            break;
        mainMenu();
    }
    cout << "\nTerima kasih telah menggunakan MENENGAH COFFEE POS & INVENTORY.\n";
    return 0;
}
