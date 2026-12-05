#ifndef MEMBERS_H
#define MEMBERS_H

#include <string>
#include <vector>

const std::string MEMBERS_DIR = "members";
const std::string MEMBERS_FILE = MEMBERS_DIR + "/members.txt";

struct Member
{
    int id;
    std::string name, phone;
    int visitCount;
    double totalSpent;
};

void ensureMembersFile();
std::vector<Member> loadMembers();
void saveMembers(const std::vector<Member> &data);
int getMemberDiscountPercent(int visitCount);
int selectOrRegisterMember(std::string &outName, int &outDiscountPercent);
void recordMemberTransaction(int memberId, double amount);
void memberMenu();

#endif
