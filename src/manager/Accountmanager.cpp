#include "../../include/manager/AccountManager.hpp"
#include "../../include/Storage/UserStorage.hpp"
#include "../../include/model/User.hpp"
#include <cstring>
#include <iostream>

AccountManager::AccountManager(UserStorage& storage):
storage(storage){
    User user{};
    if (!storage.find("root", user)){
        User root{};
        std::strcpy(root.id, "root");
        std::strcpy(root.password, "sjtu");
        std::strcpy(root.name, "root");
        root.privilege = 7;
        storage.insert(root);
    }
}
bool AccountManager::loginto(const std::string& id, const std::string& pwd, bool haspwd){
    User user;
    if (!storage.find(id.c_str(), user)){
      return false;
    }
    if (!haspwd){
        if (login.empty() || login.back().privilege <= user.privilege){
            return false;
        }
    }
    else{
        if (user.password != pwd){
            return false;
        }
    }
    login.push_back({user.id, user.privilege,""});
    return true;
}
bool AccountManager::registerUser(const std::string& id, const std::string& pwd, const std::string& name){
    User user;
    if (storage.find(id.c_str(), user)){
        return false;
    }
    std::strcpy(user.id, id.c_str());
    std::strcpy(user.password, pwd.c_str());
    std::strcpy(user.name, name.c_str());
    user.privilege = 1;
    return storage.insert(user);
}
bool AccountManager::changepwd(const std::string& id, const std::string& currentpwd, const std::string& newpwd, bool hascur){
    if (login.empty()){
        return false;
    }
    User user;
    if (!storage.find(id.c_str(), user)){
        return false;
    }
    if (hascur){
        if (user.password != currentpwd){
            return false;
        }
    }
    else{
        if (login.back().privilege != 7){
            return false;
        }
    }
    std::strcpy(user.password, newpwd.c_str());
    return storage.update(id.c_str(), user);
}
bool AccountManager::adduser(const std::string& id, const std::string& pwd, const std::string& name, int privilege){
    if (login.empty()){
        return false;
    }
    int curpri = login.back().privilege;
    if (curpri < 3){
        return false;
    }
    if (privilege != 1 && privilege != 3){
        return false;
    }
    if (privilege >= curpri){
        return false;
    }
    User user;
    if (storage.find(id.c_str(), user)){
       return false;
    }
    std::strcpy(user.id, id.c_str());
    std::strcpy(user.password, pwd.c_str());
    std::strcpy(user.name, name.c_str());
    user.privilege = privilege;
    return storage.insert(user);
}
bool AccountManager::deleteuser(const std::string& id){
    if (login.empty() || login.back().privilege != 7){
        return false;
    }
    for (const auto& account : login){
        if (account.id == id){
            return false;
        }
    }
    User user;
    if (!storage.find(id.c_str(), user)){
        return false;
    }
    return storage.remove(id.c_str());
}
bool AccountManager::quit(){
    if (login.empty()){
        return false;
    }
    if (!login.empty()){
        login.pop_back();
    }
    return true;
}
int AccountManager::getprivilege() const{
    if (login.empty()){
        return 0;
    }
    return login.back().privilege;
}
std::string AccountManager::getID() const{
    if (login.empty()){
        return "";
    }
    return login.back().id;
}
bool AccountManager::isLogged() const{
    return !login.empty();
}
std::string AccountManager::getselectedISBN() const{
    if (login.empty()){
        return "";
    }
    return login.back().selectedISBN;
}
void AccountManager::setselectedISBN(const std::string& ISBN){
    if (!login.empty()){
        login.back().selectedISBN = ISBN;
    }
}

bool AccountManager::showemployee(std::vector<std::pair<std::string, std::string>>& employees){
    if (getprivilege() < 7){
        return false;
    }
    employees.clear();
    storage.traverse([](const User& user){
        return user.privilege == 3;
    }, [&](const User& user){
        employees.emplace_back(user.id, user.name);
    });
    return true;
}

void AccountManager::updateSelectedISBN(const std::string& oldISBN, const std::string& newISBN){
    for (auto& account : login){
        if (account.selectedISBN == oldISBN){
            account.selectedISBN = newISBN;
        }
    }
}
