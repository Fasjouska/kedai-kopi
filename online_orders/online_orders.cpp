#include "online_orders.h"
#include "../cashflow/cashflow.h"
#include "../credentials/credentials.h"
#include "../products/products.h"
#include "../transactions/transactions.h"
#include "../utils/utils.h"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <utility>

using namespace std;

namespace
{
string encodeItems(const vector<pair<Product, int>> &cart)
{
    stringstream ss;
    for (size_t i = 0; i < cart.size(); i++)
    {
        if (i > 0)
            ss << ",";
        ss << cart[i].first.id << ":" << cart[i].second;
    }
    return ss.str();
}

vector<pair<int, int>> decodeItems(const string &encoded)
{
    vector<pair<int, int>> result;
    for (const auto &token : split(encoded, ','))
    {
        auto kv = split(token, ':');
        if (kv.size() == 2)
        {
            try
            {
                result.push_back({stoi(kv[0]), stoi(kv[1])});
            }
            catch (...)
            {
            }
        }
    }
    return result;
}

string formatOrderItemsSummary(const string &encoded, const vector<Product> &products)
{
    auto pairs = decodeItems(encoded);
    stringstream ss;
    for (size_t i = 0; i < pairs.size(); i++)
    {
        if (i > 0)
            ss << ", ";
        auto it = find_if(products.begin(), products.end(),
                          [&pairs, i](const Product &p)
                          { return p.id == pairs[i].first; });
        string name = (it != products.end()) ? it->name : ("ID#" + to_string(pairs[i].first));
        ss << name << " x" << pairs[i].second;
    }
    return ss.str();
}

int nextOnlineOrderId(const vector<OnlineOrder> &data)
{
    int id = 1;
    for (const auto &o : data)
        id = max(id, o.id + 1);
    return id;
}

void printOnlineOrderReceipt(const OnlineOrder &o, const vector<pair<Product, int>> &cart,
                             const string &invoice)
{
    double markup = o.total - o.subtotal;
    cout << "\n============= MENENGAH COFFEE (ONLINE) =============\n";
    cout << "Invoice   : " << invoice << "\n";
    cout << "Platform  : " << o.platform << "\n";
    cout << "Kode Order: " << o.orderCode << "\n";
    cout << "Tanggal   : " << todayDate() << " " << currentTime() << "\n";
    cout << "Kasir     : " << currentName << "\n";
    cout << "Pelanggan : " << o.customer << "\n";
    cout << "Kurir     : " << (o.courier.empty() ? "-" : o.courier) << "\n";
    cout << "----------------------------------------------------\n";
    for (const auto &item : cart)
    {
        cout << item.first.name << " x" << item.second << " = "
             << rupiah(item.first.price * item.second) << "\n";
    }
    cout << "----------------------------------------------------\n";
    cout << "Subtotal  : " << rupiah(o.subtotal) << "\n";
    cout << "Markup 15%: " << rupiah(markup) << "\n";
    cout << "TOTAL     : " << rupiah(o.total) << "\n";
    cout << "Status    : SELESAI (Diserahkan ke kurir)\n";
    cout << "====================================================\n";
}
} // namespace

void ensureOnlineOrdersFile()
{
    ensureFileExists(ONLINE_ORDERS_DIR, ONLINE_ORDERS_FILE);
}

vector<OnlineOrder> loadOnlineOrders()
{
    vector<OnlineOrder> data;
    ifstream file(ONLINE_ORDERS_FILE);
    string line;
    while (getline(file, line))
    {
        auto p = split(line);
        if (p.size() >= 10)
        {
            try
            {
                string courier = (p.size() >= 11) ? p[10] : "";
                data.push_back({stoi(p[0]), p[1], p[2], p[3], p[4], p[5],
                                p[6], stod(p[7]), stod(p[8]), p[9], courier});
            }
            catch (...)
            {
            }
        }
    }
    return data;
}

void saveOnlineOrders(const vector<OnlineOrder> &data)
{
    ofstream file(ONLINE_ORDERS_FILE);
    file << fixed << setprecision(0);
    for (const auto &o : data)
    {
        file << o.id << "|" << o.platform << "|" << o.orderCode << "|"
             << o.date << "|" << o.time << "|" << o.customer << "|"
             << o.itemsEncoded << "|" << o.subtotal << "|" << o.total << "|"
             << o.status << "|" << o.courier << "\n";
    }
}

void createOnlineOrder()
{
    auto products = loadProducts();
    if (products.empty())
    {
        cout << "Belum ada produk. Tambahkan produk terlebih dahulu.\n";
        return;
    }

    string platform;
    string prefix;
    while (true)
    {
        cout << "\nPilih platform pesanan online:\n";
        cout << "1. GrabFood\n2. GoFood\n3. ShopeeFood\n0. Batal\n";
        int p = inputInt("Pilihan: ");
        if (p == 0)
        {
            cout << "Catat pesanan online dibatalkan.\n";
            return;
        }
        if (p == 1)
        {
            platform = "GrabFood";
            prefix = "GF-";
            break;
        }
        else if (p == 2)
        {
            platform = "GoFood";
            prefix = "GO-";
            break;
        }
        else if (p == 3)
        {
            platform = "ShopeeFood";
            prefix = "SF-";
            break;
        }
        cout << "Platform tidak valid.\n";
    }

    string orderCode = inputText("Kode pesanan " + platform + " (ENTER = otomatis, 0 = batal): ");
    if (orderCode == "0")
    {
        cout << "Catat pesanan online dibatalkan.\n";
        return;
    }
    if (orderCode.empty())
        orderCode = prefix + makeInvoice().substr(3);

    string customer = inputText("Nama pelanggan (ENTER = Pelanggan Online, 0 = batal): ");
    if (customer == "0")
    {
        cout << "Catat pesanan online dibatalkan.\n";
        return;
    }
    if (customer.empty())
        customer = "Pelanggan Online";

    vector<pair<Product, int>> cart;
    auto calcSubtotal = [&cart]()
    {
        double sum = 0;
        for (const auto &item : cart)
            sum += item.first.price * item.second;
        return sum;
    };

    auto showCart = [&cart, &calcSubtotal, &platform]()
    {
        cout << "\nKERANJANG " << platform << " (Markup +15%):\n";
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
        double total = round(sub * (1.0 + ONLINE_MARKUP_RATE));
        cout << string(60, '-') << "\n";
        cout << "Subtotal menu   : " << rupiah(sub) << "\n";
        cout << "Markup (+15%)   : " << rupiah(total - sub) << "\n";
        cout << "Total platform  : " << rupiah(total) << "\n";
    };

    while (true)
    {
        cout << "\nDAFTAR PRODUK\n";
        showProducts();
        showCart();
        int id = inputInt("\nMasukkan ID produk (0 = simpan pesanan, -1 = ubah/hapus item, -2 = batal): ");
        if (id == -2)
        {
            cout << "Catat pesanan online dibatalkan.\n";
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
                cout << "1. Ubah jumlah\n2. Hapus item\n0. Kembali\n";
                int act = inputInt("Pilihan: ");
                if (act == 1)
                {
                    int newQty = inputInt("Jumlah baru (0 = hapus, -1 = batal): ");
                    if (newQty == -1)
                        continue;
                    if (newQty == 0)
                    {
                        cart.erase(cart.begin() + (idx - 1));
                        cout << "Item dihapus dari keranjang.\n";
                    }
                    else if (newQty > 0)
                    {
                        auto prodIt = find_if(products.begin(), products.end(),
                                              [&selected](const Product &p)
                                              { return p.id == selected.first.id; });
                        if (prodIt != products.end() && newQty > prodIt->stock)
                            cout << "Stok tidak mencukupi. Stok tersedia: " << prodIt->stock << "\n";
                        else
                        {
                            selected.second = newQty;
                            cout << "Jumlah diperbarui.\n";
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
        if (qty <= 0)
            continue;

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
        cout << "Produk dimasukkan ke pesanan online.\n";
    }

    auto orders = loadOnlineOrders();
    OnlineOrder o;
    o.id = nextOnlineOrderId(orders);
    o.platform = platform;
    o.orderCode = orderCode;
    o.date = todayDate();
    o.time = currentTime();
    o.customer = customer;
    o.itemsEncoded = encodeItems(cart);
    o.subtotal = calcSubtotal();
    o.total = round(o.subtotal * (1.0 + ONLINE_MARKUP_RATE));
    o.status = "Menunggu Kurir";
    o.courier = "";

    orders.push_back(o);
    saveOnlineOrders(orders);

    cout << "\nPesanan online berhasil dicatat!\n";
    cout << "ID Order : #" << o.id << " | " << o.platform << " (" << o.orderCode << ")\n";
    cout << "Total    : " << rupiah(o.total) << " (termasuk markup +15%)\n";
    cout << "Status   : Menunggu Kurir (konfirmasi saat kurir tiba di kedai).\n";
}

void showPendingOnlineOrders()
{
    auto orders = loadOnlineOrders();
    auto products = loadProducts();
    cout << "\nDAFTAR PESANAN ONLINE (MENUNGGU KURIR)\n";
    cout << string(75, '-') << "\n";
    int count = 0;
    for (const auto &o : orders)
    {
        if (o.status == "Menunggu Kurir")
        {
            cout << "ID #" << o.id << " | " << o.platform << " | Kode: " << o.orderCode
                 << " | " << o.date << " " << o.time << "\n";
            cout << "   Pelanggan: " << o.customer << " | Total: " << rupiah(o.total) << "\n";
            cout << "   Item     : " << formatOrderItemsSummary(o.itemsEncoded, products) << "\n";
            count++;
        }
    }
    if (count == 0)
        cout << "Tidak ada pesanan online yang sedang menunggu kurir.\n";
    cout << string(75, '-') << "\n";
}

void confirmOnlineOrder()
{
    auto orders = loadOnlineOrders();
    auto products = loadProducts();

    showPendingOnlineOrders();
    bool hasPending = false;
    for (const auto &o : orders)
        if (o.status == "Menunggu Kurir")
            hasPending = true;
    if (!hasPending)
        return;

    int id = inputInt("Masukkan ID pesanan yang diambil kurir (0 untuk batal): ");
    if (id == 0)
    {
        cout << "Konfirmasi dibatalkan.\n";
        return;
    }

    for (auto &o : orders)
    {
        if (o.id == id && o.status == "Menunggu Kurir")
        {
            cout << "\nDetail Pesanan:\n";
            cout << "Platform  : " << o.platform << " (" << o.orderCode << ")\n";
            cout << "Pelanggan : " << o.customer << "\n";
            cout << "Item      : " << formatOrderItemsSummary(o.itemsEncoded, products) << "\n";
            cout << "Total     : " << rupiah(o.total) << " (sudah termasuk markup +15%)\n";

            string courier = inputText("\nNama kurir (opsional, tekan ENTER lewati, 0 untuk batal): ");
            if (courier == "0")
            {
                cout << "Konfirmasi dibatalkan.\n";
                return;
            }

            int ok = inputInt("Konfirmasi kurir sudah sampai & pesanan diserahkan? (1. Ya / 0. Batal): ");
            if (ok != 1)
            {
                cout << "Konfirmasi dibatalkan.\n";
                return;
            }

            // Validasi & kurangi stok produk
            auto itemPairs = decodeItems(o.itemsEncoded);
            vector<pair<Product, int>> cart;
            for (const auto &ip : itemPairs)
            {
                auto pIt = find_if(products.begin(), products.end(),
                                   [&ip](const Product &p)
                                   { return p.id == ip.first; });
                if (pIt == products.end())
                {
                    cout << "Gagal konfirmasi: produk ID #" << ip.first << " tidak ditemukan.\n";
                    return;
                }
                if (pIt->stock < ip.second)
                {
                    cout << "Gagal konfirmasi: stok " << pIt->name << " tidak mencukupi (tersedia "
                         << pIt->stock << ").\n";
                    return;
                }
                cart.push_back({*pIt, ip.second});
            }

            for (const auto &ip : itemPairs)
            {
                for (auto &p : products)
                    if (p.id == ip.first)
                        p.stock -= ip.second;
            }
            saveProducts(products);

            o.status = "Selesai";
            o.courier = courier;
            saveOnlineOrders(orders);

            Transaction t;
            t.invoice = makeInvoice();
            t.date = todayDate();
            t.time = currentTime();
            t.cashier = currentName;
            t.customer = o.customer + " [" + o.orderCode + "]";
            t.payment = o.platform + " (Online)";
            t.total = o.total;
            t.orderType = o.platform;

            recordTransaction(t);
            addCashflow("Pemasukan", "Penjualan " + o.platform + " " + o.orderCode, o.total);

            printOnlineOrderReceipt(o, cart, t.invoice);
            return;
        }
    }
    cout << "Pesanan online dengan ID tersebut tidak ditemukan atau sudah selesai/dibatalkan.\n";
}

void cancelOnlineOrder()
{
    auto orders = loadOnlineOrders();
    showPendingOnlineOrders();
    bool hasPending = false;
    for (const auto &o : orders)
        if (o.status == "Menunggu Kurir")
            hasPending = true;
    if (!hasPending)
        return;

    int id = inputInt("Masukkan ID pesanan yang akan dibatalkan (0 untuk kembali): ");
    if (id == 0)
        return;

    for (auto &o : orders)
    {
        if (o.id == id && o.status == "Menunggu Kurir")
        {
            int ok = inputInt("Yakin batalkan pesanan " + o.platform + " (" + o.orderCode + ")? (1. Ya / 0. Batal): ");
            if (ok != 1)
            {
                cout << "Pembatalan dibatalkan.\n";
                return;
            }
            o.status = "Dibatalkan";
            saveOnlineOrders(orders);
            cout << "Pesanan online #" << o.id << " berhasil dibatalkan.\n";
            return;
        }
    }
    cout << "Pesanan online tidak ditemukan atau tidak dalam status Menunggu Kurir.\n";
}

void showAllOnlineOrders()
{
    auto orders = loadOnlineOrders();
    auto products = loadProducts();
    cout << "\nRIWAYAT SEMUA PESANAN ONLINE\n";
    cout << string(75, '-') << "\n";
    for (const auto &o : orders)
    {
        cout << "ID #" << o.id << " | " << o.platform << " (" << o.orderCode << ") | ["
             << o.status << "] | " << rupiah(o.total) << "\n";
        cout << "   " << o.date << " " << o.time << " | Pelanggan: " << o.customer;
        if (!o.courier.empty())
            cout << " | Kurir: " << o.courier;
        cout << "\n   Item: " << formatOrderItemsSummary(o.itemsEncoded, products) << "\n";
    }
    if (orders.empty())
        cout << "Belum ada data pesanan online.\n";
    cout << string(75, '-') << "\n";
}

void onlineOrderMenu()
{
    while (true)
    {
        header("PESANAN ONLINE (GRABFOOD / GOFOOD / SHOPEEFOOD)");
        cout << "1. Catat pesanan online masuk (Markup +15%)\n";
        cout << "2. Konfirmasi pesanan (Kurir sampai)\n";
        cout << "3. Lihat pesanan menunggu kurir\n";
        cout << "4. Batalkan pesanan online\n";
        cout << "5. Riwayat semua pesanan online\n";
        cout << "0. Kembali\n";
        int c = inputInt("Pilihan: ");
        if (c == 0)
            return;
        if (c == 1)
            createOnlineOrder();
        else if (c == 2)
            confirmOnlineOrder();
        else if (c == 3)
            showPendingOnlineOrders();
        else if (c == 4)
            cancelOnlineOrder();
        else if (c == 5)
            showAllOnlineOrders();
        else
            cout << "Pilihan tidak tersedia.\n";
        pauseScreen();
    }
}
