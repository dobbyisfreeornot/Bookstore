#ifndef ACCOUNTMANAGER_HPP
#define ACCOUNTMANAGER_HPP
#include <string>
#include <vector>
#include "../Storage/UserStorage.hpp"

class AccountManager{
private:
struct LoginInfo{
    std::string id;
    int privilege;
    std::string selectedISBN;
};
UserStorage& storage;
std::vector<LoginInfo> login;
public:
AccountManager(UserStorage& storage);
bool loginto(const std::string& id, const std::string& pwd, bool haspwd);
bool registerUser(const std::string& id, const std::string& pwd, const std::string& name);
bool changepwd(const std::string& id, const std::string& currentpwd, const std::string& newpwd, bool hascur);
bool adduser(const std::string& id, const std::string& pwd, const std::string& name, int privilege);
bool deleteuser(const std::string& id);
bool quit();
int getprivilege() const;
std::string getID() const;
bool isLogged() const;
std::string getselectedISBN() const;
void setselectedISBN(const std::string& ISBN);
bool showemployee(std::vector<std::pair<std::string, std::string>>& employees);
void updateSelectedISBN(const std::string& oldISBN, const std::string& newISBN);
};

#endif
