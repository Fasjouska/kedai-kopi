#ifndef CREDENTIALS_H
#define CREDENTIALS_H

#include <string>
#include <vector>

const std::string CREDENTIALS_DIR = "credentials";
const std::string USERS_FILE = CREDENTIALS_DIR + "/users.txt";

struct User
{
    std::string username, password, role, name;
};

extern std::string currentUsername;
extern std::string currentRole;
extern std::string currentName;

void ensureUsersFile();
std::vector<User> loadUsers();
void saveUsers(const std::vector<User> &data);
bool login();
bool isAdminOrOwner();
void resetBaristaPasswordMenu();

#endif
