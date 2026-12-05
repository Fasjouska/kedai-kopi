#include "products.h"
#include "../credentials/credentials.h"
#include "../utils/utils.h"

#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>

using namespace std;

void ensureProductsFile()
{
    ensureFileExists(PRODUCTS_DIR, PRODUCTS_FILE);
    ifstream prodCheck(PRODUCTS_FILE);
    if (prodCheck.peek() == ifstream::traits_type::eof())
    {
        ofstream out(PRODUCTS_FILE);
        out << "1|Kopi Susu 2 Sisi (Iced)|Signature|20000|50\n";
        out << "2|Kopi Susu Gula Aren (Iced)|Signature|22000|50\n";
        out << "3|Kopi Magic Vanilla (Iced)|Signature|23000|50\n";
        out << "4|Butterscotch Society (Iced)|Signature|26000|50\n";
        out << "5|Tubruk (Hot)|Coffee|10000|50\n";
        out << "6|Filter Coffee (Iced)|Coffee|22000|50\n";
        out << "7|Black Americano (Iced)|Coffee|18000|50\n";
        out << "8|Berry Americano (Iced)|Coffee|20000|50\n";
        out << "9|Lemon Americano (Iced)|Coffee|23000|50\n";
        out << "10|Espresso (Hot)|Coffee|16000|50\n";
        out << "11|On The Rock (Iced)|Coffee|18000|50\n";
        out << "12|Caffe Latte (Hot)|Coffee|22000|50\n";
        out << "13|Cappuccino (Hot)|Coffee|22000|50\n";
        out << "14|Iced Latte|Coffee|21000|50\n";
        out << "15|Matcha Kyoto (Hot)|Non Coffee|25000|50\n";
        out << "16|Matcha Kyoto (Iced)|Non Coffee|25000|50\n";
        out << "17|Matcha Berry Bliss (Iced)|Non Coffee|25000|50\n";
        out << "18|Cokelat Bali Nismara (Iced)|Non Coffee|24000|50\n";
        out << "19|Sugus Iced|Non Coffee|20000|50\n";
        out << "20|Sugus Iced Ice Cream|Non Coffee|23000|50\n";
        out << "21|Vanilla Signature (Iced)|Non Coffee|20000|50\n";
        out << "22|Strawberry Jam (Iced)|Non Coffee|19000|50\n";
        out << "23|Strawberry Jam Ice Cream (Iced)|Non Coffee|22000|50\n";
        out << "24|Extra Shot Coffee|Additional|5000|50\n";
        out << "25|Extra Ice 1 Glass|Additional|2000|50\n";
        out << "26|Mineral Water|Additional|4000|50\n";
        out << "27|Lemon Tea (Hot)|Tea Series|15000|50\n";
        out << "28|Lemon Tea (Iced)|Tea Series|15000|50\n";
        out << "29|Raspberry Hibiscus (Iced)|Tea Series|14000|50\n";
        out << "30|Tea Malabar (Hot)|Tea Series|12000|50\n";
        out << "31|Tea Malabar (Iced)|Tea Series|12000|50\n";
        out << "32|Pure Tea (Hot)|Tea Series|10000|50\n";
        out << "33|Pure Tea (Iced)|Tea Series|10000|50\n";
        out << "34|Telur|Other|5000|50\n";
        out << "35|Mix Platter|Snack|25000|50\n";
        out << "36|Kentang Goreng|Snack|20000|50\n";
        out << "37|Singkong Keju|Snack|18000|50\n";
        out << "38|Pisang Cokelat Crispy|Snack|18000|50\n";
        out << "39|Dimsum Original|Food|18000|50\n";
        out << "40|Dimsum Chili Oil|Food|21000|50\n";
        out << "41|Dimsum Lumer|Food|21000|50\n";
        out << "42|Baso Aci|Food|17000|50\n";
        out << "43|Indomie Rebus/Goreng|Food|10000|50\n";
        out << "44|Indomie Double|Food|15000|50\n";
    }
}

vector<Product> loadProducts()
{
    vector<Product> data;
    ifstream file(PRODUCTS_FILE);
    string line;
    while (getline(file, line))
    {
        auto p = split(line);
        if (p.size() >= 5)
        {
            try
            {
                data.push_back({stoi(p[0]), p[1], p[2], stod(p[3]), stoi(p[4])});
            }
            catch (...)
            {
            }
        }
    }
    return data;
}

void saveProducts(const vector<Product> &data)
{
    ofstream file(PRODUCTS_FILE);
    file << fixed << setprecision(0);
    for (const auto &p : data)
        file << p.id << "|" << p.name << "|" << p.category << "|"
             << p.price << "|" << p.stock << "\n";
}

void showProducts()
{
    auto data = loadProducts();
    cout << left << setw(6) << "ID" << setw(34) << "Nama Produk"
         << setw(14) << "Kategori" << setw(14) << "Harga" << "Stok\n";
    cout << string(75, '-') << "\n";
    for (const auto &p : data)
    {
        cout << left << setw(6) << p.id << setw(34) << p.name.substr(0, 32)
             << setw(14) << p.category.substr(0, 12)
             << setw(14) << fixed << setprecision(0) << p.price << p.stock << "\n";
    }
    if (data.empty())
        cout << "Belum ada data produk.\n";
}

int nextProductId(const vector<Product> &data)
{
    int id = 1;
    for (const auto &p : data)
        id = max(id, p.id + 1);
    return id;
}

void addProduct()
{
    auto data = loadProducts();
    Product p;
    p.id = nextProductId(data);
    cout << "(Ketik 0 untuk membatalkan, khusus stok ketik -1 untuk batal)\n";
    p.name = inputText("Nama produk (0 untuk batal): ");
    if (p.name == "0")
    {
        cout << "Tambah produk dibatalkan.\n";
        return;
    }
    p.category = inputText("Kategori (0 untuk batal): ");
    if (p.category == "0")
    {
        cout << "Tambah produk dibatalkan.\n";
        return;
    }
    p.price = inputDouble("Harga (0 untuk batal): Rp ");
    if (p.price == 0)
    {
        cout << "Tambah produk dibatalkan.\n";
        return;
    }
    p.stock = inputInt("Stok awal (-1 untuk batal): ");
    if (p.stock == -1)
    {
        cout << "Tambah produk dibatalkan.\n";
        return;
    }
    if (p.name.empty() || p.category.empty() || p.stock < 0)
    {
        cout << "Data tidak valid. Produk tidak disimpan.\n";
        return;
    }
    data.push_back(p);
    saveProducts(data);
    cout << "Produk berhasil ditambahkan.\n";
}

void editProduct()
{
    auto data = loadProducts();
    showProducts();
    int id = inputInt("\nMasukkan ID produk yang akan diedit (0 untuk batal): ");
    if (id == 0)
    {
        cout << "Edit produk dibatalkan.\n";
        return;
    }
    for (auto &p : data)
    {
        if (p.id == id)
        {
            cout << "(Tekan ENTER = tidak diubah, ketik 0 = batal, khusus stok ketik -1 = batal)\n";
            string newName = inputText("Nama baru [" + p.name + "]: ");
            if (newName == "0")
            {
                cout << "Edit produk dibatalkan.\n";
                return;
            }
            string newCat = inputText("Kategori baru [" + p.category + "]: ");
            if (newCat == "0")
            {
                cout << "Edit produk dibatalkan.\n";
                return;
            }
            string newPriceStr = inputText("Harga baru [" + to_string(static_cast<long long>(p.price)) + "]: Rp ");
            if (newPriceStr == "0")
            {
                cout << "Edit produk dibatalkan.\n";
                return;
            }
            string newStockStr = inputText("Stok baru [" + to_string(p.stock) + "] (-1 batal): ");
            if (newStockStr == "-1")
            {
                cout << "Edit produk dibatalkan.\n";
                return;
            }

            if (!newName.empty())
                p.name = newName;
            if (!newCat.empty())
                p.category = newCat;
            if (!newPriceStr.empty())
            {
                try
                {
                    double val = stod(newPriceStr);
                    if (val < 0)
                    {
                        cout << "Harga tidak boleh negatif.\n";
                        return;
                    }
                    p.price = val;
                }
                catch (...)
                {
                    cout << "Format harga tidak valid.\n";
                    return;
                }
            }
            if (!newStockStr.empty())
            {
                try
                {
                    int val = stoi(newStockStr);
                    if (val < 0)
                    {
                        cout << "Stok tidak boleh negatif.\n";
                        return;
                    }
                    p.stock = val;
                }
                catch (...)
                {
                    cout << "Format stok tidak valid.\n";
                    return;
                }
            }

            saveProducts(data);
            cout << "Produk berhasil diperbarui.\n";
            return;
        }
    }
    cout << "Produk dengan ID tersebut tidak ditemukan.\n";
}

void deleteProduct()
{
    auto data = loadProducts();
    showProducts();
    int id = inputInt("\nMasukkan ID produk yang akan dihapus (0 untuk batal): ");
    if (id == 0)
    {
        cout << "Hapus produk dibatalkan.\n";
        return;
    }
    auto it = find_if(data.begin(), data.end(),
                      [id](const Product &p)
                      { return p.id == id; });
    if (it == data.end())
    {
        cout << "Produk tidak ditemukan.\n";
        return;
    }
    int confirm = inputInt("Yakin hapus \"" + it->name + "\"? (1. Ya / 0. Batal): ");
    if (confirm != 1)
    {
        cout << "Hapus produk dibatalkan.\n";
        return;
    }
    data.erase(it);
    saveProducts(data);
    cout << "Produk berhasil dihapus.\n";
}

void productMenu()
{
    while (true)
    {
        header("MANAJEMEN PRODUK");
        cout << "1. Tampilkan produk\n2. Tambah produk\n3. Edit produk\n4. Hapus produk\n0. Kembali\n";
        int c = inputInt("Pilihan: ");
        if (c == 0)
            return;
        if (c == 1)
            showProducts();
        else if (c == 2 && isAdminOrOwner())
            addProduct();
        else if (c == 3 && isAdminOrOwner())
            editProduct();
        else if (c == 4 && isAdminOrOwner())
            deleteProduct();
        else
            cout << "Pilihan tidak tersedia atau hak akses tidak cukup.\n";
        pauseScreen();
    }
}
