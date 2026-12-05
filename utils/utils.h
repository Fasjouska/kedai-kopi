#ifndef UTILS_H
#define UTILS_H

#include <iostream>
#include <string>
#include <vector>

void pauseScreen();
void clearScreen();
std::string trim(const std::string &s);
int inputInt(const std::string &prompt);
double inputDouble(const std::string &prompt, bool allowCancelMinusOne = false);
std::string inputText(const std::string &prompt);
std::string todayDate();
std::string currentTime();
std::string makeInvoice();
void ensureDir(const std::string &dir);
void ensureFileExists(const std::string &dir, const std::string &filePath);
std::vector<std::string> split(const std::string &line, char delimiter = '|');
std::string rupiah(double amount);
void header(const std::string &title);

#endif
