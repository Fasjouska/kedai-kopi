#include "transactions.h"
#include "../cashflow/cashflow.h"
#include "../credentials/credentials.h"
#include "../members/members.h"
#include "../utils/utils.h"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>

using namespace std;

void ensureTransactionsFile()
{
    ensureFileExists(TRANSACTIONS_DIR, TRANSACTIONS_FILE);
}

vector<Transaction> loadTransactions()
{
    vector<Transaction> data;
    ifstream file(TRANSACTIONS_FILE);
    string line;
    while (getline(file, line))
    {
        auto p = split(line);
        if (p.size() >= 7)
        {
            try
            {
                string oType = (p.size() >= 8 && !p[7].empty()) ? p[7] : "Dine In";
                data.push_back({p[0], p[1], p[2], p[3], p[4], p[5], stod(p[6]), oType});
            }
            catch (...)
            {
            }
        }
    }
    return data;
}

void recordTransaction(const Transaction &t)
{
    ofstream tx(TRANSACTIONS_FILE, ios::app);
    tx << fixed << setprecision(0);
    tx << t.invoice << "|" << t.date << "|" << t.time << "|" << t.cashier
       << "|" << t.customer << "|" << t.payment << "|" << t.total
       << "|" << (t.orderType.empty() ? "Dine In" : t.orderType) << "\n";
}

void printReceipt(const Transaction &t, const vector<pair<Product, int>> &cart,
                  double subtotal, int discountPercent, double discountAmount,
                  double paid, double change)
{
    cout << "\n================= MENENGAH COFFEE =================\n";
    cout << "Invoice  : " << t.invoice << "\n";
    cout << "Tanggal  : " << t.date << " " << t.time << "\n";
    cout << "Kasir    : " << t.cashier << "\n";
    cout << "Pelanggan: " << t.customer << "\n";
    cout << "Tipe     : " << t.orderType << "\n";
    cout << "---------------------------------------------------\n";
    for (const auto &item : cart)
    {
        cout << item.first.name << " x" << item.second << " = "
             << rupiah(item.first.price * item.second) << "\n";
    }
    cout << "---------------------------------------------------\n";
    if (discountPercent > 0)
    {
        cout << "Subtotal : " << rupiah(subtotal) << "\n";
        cout << "Diskon " << discountPercent << "%: -" << rupiah(discountAmount) << "\n";
    }
    cout << "TOTAL    : " << rupiah(t.total) << "\n";
    cout << "Bayar    : " << rupiah(paid) << "\n";
    cout << "Kembali  : " << rupiah(change) << "\n";
    cout << "Metode   : " << t.payment << "\n";
    cout << "              Terima kasih!\n";
    cout << "===================================================\n";
}

void createTransaction()
{
    auto products = loadProducts();
    if (products.empty())
    {
        cout << "Belum ada produk. Tambahkan produk terlebih dahulu.\n";
        return;
    }

    string customer;
    int discountPercent = 0;
    int memberId = selectOrRegisterMember(customer, discountPercent);
    if (memberId == -1)
    {
        cout << "Transaksi dibatalkan.\n";
        return;
    }

    string orderType;
    while (true)
    {
        cout << "\nTipe pesanan:\n1. Dine In\n2. Takeaway\n0. Batalkan transaksi\n";
        int ot = inputInt("Pilih tipe pesanan: ");
        if (ot == 0)
        {
            cout << "Transaksi dibatalkan.\n";
            return;
        }
        if (ot == 1)
        {
            orderType = "Dine In";
            break;
        }
        else if (ot == 2)
        {
            orderType = "Takeaway";
            break;
        }
        cout << "Pilihan tipe pesanan tidak valid.\n";
    }

    vector<pair<Product, int>> cart;
    auto calcSubtotal = [&cart]()
    {
        double sum = 0;
        for (const auto &item : cart)
            sum += item.first.price * item.second;
        return sum;
    };

    auto showCart = [&cart, &calcSubtotal, discountPercent]()
    {
        cout << "\nKERANJANG SAAT INI:\n";
        if (cart.empty())
        {
            cout << "(Keranjang masih kosong)\n";
            return;
        }
        cout << string(60, '-') << "\n";
        for (size_t i = 0; i < cart.size(); i++)
        {
            cout << (i + 1) << ". " << cart[i].first.name << " x" << cart[i].second
                 << " = " << rupiah(cart[i].first.price * cart[i].second) << "\n";
        }
        double sub = calcSubtotal();
        double discAmt = round(sub * (discountPercent / 100.0));
        cout << string(60, '-') << "\n";
        if (discountPercent > 0)
        {
            cout << "Subtotal         : " << rupiah(sub) << "\n";
            cout << "Diskon Member " << discountPercent << "% : -" << rupiah(discAmt) << "\n";
            cout << "Total sementara  : " << rupiah(sub - discAmt) << "\n";
        }
        else
        {
            cout << "Total sementara: " << rupiah(sub) << "\n";
        }
    };

    double subtotal = 0;
    double discountAmount = 0;
    double total = 0;
    string payment;
    int method = 0;
    double paid = 0;

    while (true)
    {
        // Tahap 1: Input & kelola keranjang
        while (true)
        {
            cout << "\nDAFTAR PRODUK\n";
            showProducts();
            showCart();
            int id = inputInt("\nMasukkan ID produk (0 = bayar, -1 = ubah/hapus item keranjang, -2 = batal): ");
            if (id == -2)
            {
                cout << "Transaksi dibatalkan.\n";
                return;
            }
            if (id == -1)
            {
                if (cart.empty())
                {
                    cout << "Keranjang masih kosong.\n";
                    continue;
                }
                while (!cart.empty())
                {
                    showCart();
                    int idx = inputInt("Pilih nomor item yang ingin diubah/dihapus (0 untuk kembali): ");
                    if (idx == 0)
                        break;
                    if (idx < 1 || idx > static_cast<int>(cart.size()))
                    {
                        cout << "Nomor item tidak valid.\n";
                        continue;
                    }
                    auto &selected = cart[static_cast<size_t>(idx - 1)];
                    cout << "Item dipilih: " << selected.first.name << " (x" << selected.second << ")\n";
                    cout << "1. Ubah jumlah\n2. Hapus item dari keranjang\n0. Kembali\n";
                    int act = inputInt("Pilihan: ");
                    if (act == 1)
                    {
                        int newQty = inputInt("Jumlah baru (0 untuk hapus item, -1 untuk batal): ");
                        if (newQty == -1)
                            continue;
                        if (newQty == 0)
                        {
                            cart.erase(cart.begin() + (idx - 1));
                            cout << "Item dihapus dari keranjang.\n";
                        }
                        else if (newQty < 0)
                        {
                            cout << "Jumlah tidak valid.\n";
                        }
                        else
                        {
                            auto prodIt = find_if(products.begin(), products.end(),
                                                  [&selected](const Product &p)
                                                  { return p.id == selected.first.id; });
                            if (prodIt != products.end() && newQty > prodIt->stock)
                            {
                                cout << "Stok tidak mencukupi. Stok tersedia: " << prodIt->stock << "\n";
                            }
                            else
                            {
                                selected.second = newQty;
                                cout << "Jumlah item berhasil diperbarui.\n";
                            }
                        }
                    }
                    else if (act == 2)
                    {
                        cart.erase(cart.begin() + (idx - 1));
                        cout << "Item dihapus dari keranjang.\n";
                    }
                }
                continue;
            }
            if (id == 0)
            {
                if (cart.empty())
                {
                    cout << "Keranjang masih kosong. Tambahkan produk dulu atau ketik -2 untuk batal.\n";
                    continue;
                }
                break;
            }

            auto it = find_if(products.begin(), products.end(),
                              [id](const Product &p)
                              { return p.id == id; });
            if (it == products.end())
            {
                cout << "Produk tidak ditemukan.\n";
                continue;
            }
            int qty = inputInt("Jumlah (0 untuk batal tambah item ini): ");
            if (qty == 0)
            {
                cout << "Batal menambahkan item ini.\n";
                continue;
            }
            if (qty < 0)
            {
                cout << "Jumlah harus lebih dari nol.\n";
                continue;
            }

            int already = 0;
            for (const auto &item : cart)
                if (item.first.id == id)
                    already += item.second;
            if (qty + already > it->stock)
            {
                cout << "Stok tidak mencukupi. Stok tersedia: " << it->stock - already << "\n";
                continue;
            }

            auto cartIt = find_if(cart.begin(), cart.end(),
                                  [id](const pair<Product, int> &item)
                                  { return item.first.id == id; });
            if (cartIt != cart.end())
                cartIt->second += qty;
            else
                cart.push_back({*it, qty});
            cout << "Produk dimasukkan ke keranjang.\n";
        }

        // Tahap 2: Pembayaran (masih bisa kembali ubah keranjang)
        subtotal = calcSubtotal();
        discountAmount = round(subtotal * (discountPercent / 100.0));
        total = subtotal - discountAmount;
        showCart();
        cout << "\nTotal yang harus dibayar: " << rupiah(total) << "\n";

        bool backToCart = false;
        while (true)
        {
            cout << "Metode pembayaran:\n1. Tunai\n2. QRIS\n3. Debit\n4. Transfer\n5. Kembali ubah keranjang\n0. Batalkan transaksi\n";
            method = inputInt("Pilih metode: ");
            if (method == 0)
            {
                cout << "Transaksi dibatalkan.\n";
                return;
            }
            if (method == 5)
            {
                backToCart = true;
                break;
            }
            if (method == 1)
            {
                payment = "Tunai";
                break;
            }
            else if (method == 2)
            {
                payment = "QRIS";
                break;
            }
            else if (method == 3)
            {
                payment = "Debit";
                break;
            }
            else if (method == 4)
            {
                payment = "Transfer";
                break;
            }
            cout << "Metode tidak valid. Silakan pilih lagi.\n";
        }

        if (backToCart)
            continue;

        paid = total;
        if (method == 1)
        {
            while (true)
            {
                paid = inputDouble("Uang diterima (0 = batal, -1 = kembali ubah keranjang): Rp ", true);
                if (paid == 0)
                {
                    cout << "Transaksi dibatalkan.\n";
                    return;
                }
                if (paid == -1)
                {
                    backToCart = true;
                    break;
                }
                if (paid < total)
                {
                    cout << "Pembayaran gagal! Uang kurang " << rupiah(total - paid)
                         << ". Silakan masukkan nominal ulang.\n";
                    continue;
                }
                break;
            }
        }

        if (backToCart)
            continue;

        break;
    }
    double change = paid - total;

    // Kurangi stok produk setelah pembayaran dinyatakan valid.
    for (const auto &item : cart)
    {
        for (auto &p : products)
            if (p.id == item.first.id)
                p.stock -= item.second;
    }
    saveProducts(products);

    Transaction t;
    t.invoice = makeInvoice();
    t.date = todayDate();
    t.time = currentTime();
    t.cashier = currentName;
    t.customer = customer;
    t.payment = payment;
    t.total = total;
    t.orderType = orderType;

    recordTransaction(t);
    addCashflow("Pemasukan", "Penjualan " + t.invoice + " (" + t.orderType + ")", total);
    recordMemberTransaction(memberId, total);

    printReceipt(t, cart, subtotal, discountPercent, discountAmount, paid, change);
}

void searchInvoice()
{
    string key = inputText("Masukkan nomor invoice: ");
    auto data = loadTransactions();
    bool found = false;
    for (const auto &t : data)
    {
        if (t.invoice.find(key) != string::npos)
        {
            cout << "\nInvoice  : " << t.invoice << "\nTanggal  : " << t.date
                 << " " << t.time << "\nKasir    : " << t.cashier
                 << "\nPelanggan: " << t.customer << "\nTipe     : " << t.orderType
                 << "\nPembayaran: " << t.payment
                 << "\nTotal    : " << rupiah(t.total) << "\n";
            found = true;
        }
    }
    if (!found)
        cout << "Invoice tidak ditemukan.\n";
}

void posMenu()
{
    while (true)
    {
        header("POINT OF SALE / TRANSAKSI");
        cout << "1. Buat transaksi baru\n2. Cari invoice\n3. Lihat riwayat transaksi\n0. Kembali\n";
        int c = inputInt("Pilihan: ");
        if (c == 0)
            return;
        if (c == 1)
            createTransaction();
        else if (c == 2)
            searchInvoice();
        else if (c == 3)
        {
            auto tx = loadTransactions();
            if (tx.empty())
                cout << "Belum ada riwayat transaksi.\n";
            for (const auto &t : tx)
                cout << t.invoice << " | " << t.date << " | " << t.orderType << " | "
                     << t.customer << " | " << t.payment << " | " << rupiah(t.total) << "\n";
        }
        else
            cout << "Pilihan tidak tersedia.\n";
        pauseScreen();
    }
}

void reportMenu()
{
    if (!isAdminOrOwner())
    {
        cout << "Laporan hanya dapat diakses admin/owner.\n";
        pauseScreen();
        return;
    }
    while (true)
    {
        header("LAPORAN PENJUALAN DAN CASHFLOW");
        cout << "1. Laporan penjualan harian\n2. Laporan penjualan bulanan\n3. Ringkasan cashflow\n4. Performa penjualan (grafik teks)\n0. Kembali\n";
        int c = inputInt("Pilihan: ");
        if (c == 0)
            return;

        auto tx = loadTransactions();
        if (c == 1)
        {
            double allSum = 0;
            cout << "\nSEMUA TRANSAKSI PENJUALAN\n";
            cout << string(75, '-') << "\n";
            for (const auto &t : tx)
            {
                cout << t.invoice << " | " << t.date << " " << t.time << " | "
                     << t.orderType << " | " << t.customer << " | " << t.payment
                     << " | " << rupiah(t.total) << "\n";
                allSum += t.total;
            }
            if (tx.empty())
                cout << "Belum ada transaksi penjualan.\n";
            cout << string(75, '-') << "\n";
            cout << "Total transaksi : " << tx.size() << "\n";
            cout << "Total penjualan : " << rupiah(allSum) << "\n";

            while (true)
            {
                string period = inputText("\nFilter tanggal (YYYY-MM-DD, tekan ENTER untuk kembali): ");
                if (period.empty())
                    break;
                double sum = 0;
                int count = 0;
                cout << "\nTRANSAKSI TANGGAL " << period << "\n";
                cout << string(75, '-') << "\n";
                for (const auto &t : tx)
                {
                    if (t.date == period)
                    {
                        cout << t.invoice << " | " << t.date << " " << t.time << " | "
                             << t.orderType << " | " << t.customer << " | " << t.payment
                             << " | " << rupiah(t.total) << "\n";
                        sum += t.total;
                        count++;
                    }
                }
                if (count == 0)
                    cout << "Tidak ada transaksi pada tanggal tersebut.\n";
                cout << string(75, '-') << "\n";
                cout << "Jumlah transaksi: " << count << "\n";
                cout << "Total penjualan : " << rupiah(sum) << "\n";
            }
            continue;
        }
        else if (c == 2)
        {
            vector<pair<string, pair<int, double>>> months;
            double allSum = 0;
            for (const auto &t : tx)
            {
                if (t.date.size() < 7)
                    continue;
                string m = t.date.substr(0, 7);
                auto it = find_if(months.begin(), months.end(),
                                  [&m](const pair<string, pair<int, double>> &x)
                                  { return x.first == m; });
                if (it == months.end())
                    months.push_back({m, {1, t.total}});
                else
                {
                    it->second.first++;
                    it->second.second += t.total;
                }
                allSum += t.total;
            }
            sort(months.begin(), months.end());

            cout << "\nRINGKASAN PENJUALAN SEMUA BULAN\n";
            cout << string(60, '-') << "\n";
            for (const auto &m : months)
            {
                cout << m.first << " | " << m.second.first << " transaksi | "
                     << rupiah(m.second.second) << "\n";
            }
            if (months.empty())
                cout << "Belum ada transaksi penjualan.\n";
            cout << string(60, '-') << "\n";
            cout << "Total transaksi : " << tx.size() << "\n";
            cout << "Total penjualan : " << rupiah(allSum) << "\n";

            while (true)
            {
                string period = inputText("\nFilter bulan (YYYY-MM, tekan ENTER untuk kembali): ");
                if (period.empty())
                    break;
                double sum = 0;
                int count = 0;
                cout << "\nTRANSAKSI BULAN " << period << "\n";
                cout << string(75, '-') << "\n";
                for (const auto &t : tx)
                {
                    if (t.date.size() >= 7 && t.date.substr(0, 7) == period)
                    {
                        cout << t.invoice << " | " << t.date << " " << t.time << " | "
                             << t.orderType << " | " << t.customer << " | " << t.payment
                             << " | " << rupiah(t.total) << "\n";
                        sum += t.total;
                        count++;
                    }
                }
                if (count == 0)
                    cout << "Tidak ada transaksi pada bulan tersebut.\n";
                cout << string(75, '-') << "\n";
                cout << "Jumlah transaksi: " << count << "\n";
                cout << "Total penjualan : " << rupiah(sum) << "\n";
            }
            continue;
        }
        else if (c == 3)
        {
            double income = 0, expense = 0;
            for (const auto &x : loadCashflow())
            {
                if (x.type == "Pemasukan")
                    income += x.amount;
                else if (x.type == "Pengeluaran")
                    expense += x.amount;
            }
            cout << "Total pemasukan   : " << rupiah(income) << "\n";
            cout << "Total pengeluaran : " << rupiah(expense) << "\n";
            cout << "Selisih cashflow  : " << rupiah(income - expense) << "\n";
        }
        else if (c == 4)
        {
            auto showChart = [&tx](const string &filter)
            {
                vector<pair<string, double>> days;
                for (const auto &t : tx)
                {
                    if (!filter.empty() && t.date.rfind(filter, 0) != 0)
                        continue;
                    auto it = find_if(days.begin(), days.end(),
                                      [&t](const pair<string, double> &d)
                                      { return d.first == t.date; });
                    if (it == days.end())
                        days.push_back({t.date, t.total});
                    else
                        it->second += t.total;
                }
                sort(days.begin(), days.end());
                cout << "\nGRAFIK PENJUALAN " << (filter.empty() ? "(SEMUA PERIODE)" : filter) << "\n";
                cout << string(65, '-') << "\n";
                for (const auto &d : days)
                {
                    cout << d.first << " | ";
                    int bars = static_cast<int>(d.second / 10000);
                    bars = min(bars, 50);
                    for (int i = 0; i < bars; i++)
                        cout << '#';
                    cout << " " << rupiah(d.second) << "\n";
                }
                if (days.empty())
                    cout << "Belum ada transaksi pada periode tersebut.\n";
                cout << string(65, '-') << "\n";
                cout << "(Setiap # mewakili kurang lebih Rp10.000, maksimal 50 karakter per hari.)\n";
            };

            showChart("");
            while (true)
            {
                string filter = inputText("\nFilter bulan/tanggal (YYYY-MM / YYYY-MM-DD, tekan ENTER untuk kembali): ");
                if (filter.empty())
                    break;
                showChart(filter);
            }
            continue;
        }
        else
            cout << "Pilihan tidak tersedia.\n";
        pauseScreen();
    }
}
