#ifndef ONLINE_ORDERS_H
#define ONLINE_ORDERS_H

#include <string>
#include <vector>

const std::string ONLINE_ORDERS_DIR = "online_orders";
const std::string ONLINE_ORDERS_FILE = ONLINE_ORDERS_DIR + "/online_orders.txt";
const double ONLINE_MARKUP_RATE = 0.15;

struct OnlineOrder
{
    int id;
    std::string platform;     // GrabFood, GoFood, ShopeeFood
    std::string orderCode;    // Kode pesanan platform
    std::string date;
    std::string time;
    std::string customer;
    std::string itemsEncoded; // Format: productId:qty,productId:qty
    double subtotal;
    double total;             // Termasuk markup +15%
    std::string status;       // Menunggu Kurir, Selesai, Dibatalkan
    std::string courier;      // Nama kurir saat konfirmasi
};

void ensureOnlineOrdersFile();
std::vector<OnlineOrder> loadOnlineOrders();
void saveOnlineOrders(const std::vector<OnlineOrder> &data);
void createOnlineOrder();
void confirmOnlineOrder();
void cancelOnlineOrder();
void showPendingOnlineOrders();
void showAllOnlineOrders();
void onlineOrderMenu();

#endif
