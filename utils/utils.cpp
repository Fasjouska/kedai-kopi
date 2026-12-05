#include "utils.h"

#include <cstdlib>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <limits>
#include <sstream>

using namespace std;

void pauseScreen()
{
    cout << "\nTekan ENTER untuk melanjutkan...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void clearScreen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

string trim(const string &s)
{
    size_t first = s.find_first_not_of(" \t\r\n");
    if (first == string::npos)
        return "";
    size_t last = s.find_last_not_of(" \t\r\n");
    return s.substr(first, last - first + 1);
}

int inputInt(const string &prompt)
{
    int value;
    while (true)
    {
        cout << prompt;
        if (cin >> value)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Input harus berupa angka bulat.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double inputDouble(const string &prompt, bool allowCancelMinusOne)
{
    double value;
    while (true)
    {
        cout << prompt;
        if (cin >> value && (value >= 0 || (allowCancelMinusOne && value == -1)))
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Input harus berupa angka dan tidak boleh negatif.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string inputText(const string &prompt)
{
    while (true)
    {
        string value;
        cout << prompt;
        getline(cin, value);
        value = trim(value);
        if (value.find('|') != string::npos)
        {
            cout << "Input tidak boleh mengandung karakter '|'. Silakan ulangi.\n";
            continue;
        }
        return value;
    }
}

string todayDate()
{
    time_t now = time(nullptr);
    tm *local = localtime(&now);
    stringstream ss;
    ss << put_time(local, "%Y-%m-%d");
    return ss.str();
}

string currentTime()
{
    time_t now = time(nullptr);
    tm *local = localtime(&now);
    stringstream ss;
    ss << put_time(local, "%H:%M:%S");
    return ss.str();
}

string makeInvoice()
{
    time_t now = time(nullptr);
    tm *local = localtime(&now);
    stringstream ss;
    ss << "INV" << put_time(local, "%Y%m%d%H%M%S");
    return ss.str();
}

void ensureDir(const string &dir)
{
    std::filesystem::create_directories(dir);
}

void ensureFileExists(const string &dir, const string &filePath)
{
    ensureDir(dir);
    ifstream check(filePath);
    if (!check.good())
    {
        ofstream create(filePath);
    }
}

vector<string> split(const string &line, char delimiter)
{
    vector<string> result;
    string item;
    stringstream ss(line);
    while (getline(ss, item, delimiter))
        result.push_back(item);
    return result;
}

string rupiah(double amount)
{
    stringstream ss;
    ss << fixed << setprecision(0) << amount;
    string number = ss.str();
    int insertPosition = static_cast<int>(number.length()) - 3;
    while (insertPosition > 0)
    {
        number.insert(static_cast<size_t>(insertPosition), ".");
        insertPosition -= 3;
    }
    return "Rp " + number;
}

void header(const string &title)
{
    clearScreen();
    cout << "============================================================\n";
    cout << "                 MENENGAH COFFEE\n";
    cout << "          POS & INVENTORY MANAGEMENT SYSTEM\n";
    cout << "============================================================\n";
    cout << title << "\n";
    cout << "------------------------------------------------------------\n";
}
