#include "../../include/parser/Accountstatement.hpp"
#include "../../include/Bookstore.hpp"
#include <iostream>

void SuStatement::execute(Bookstore& bookstore,const std::string& cmd) const {
    if (!bookstore.accountmanager.loginto(id, password, haspassword)){
        std::cout << "Invalid\n";
        return;
    }
    bookstore.logmanager.addlog(cmd);
}


void LogoutStatement::execute(Bookstore& bookstore,const std::string& cmd) const {
    if (!bookstore.accountmanager.isLogged()){
        std::cout << "Invalid\n";
        return;
    }
    bookstore.logmanager.addlog(cmd);
    bookstore.accountmanager.quit();
}


void RegisterStatement::execute(Bookstore& bookstore,const std::string& cmd) const {
    if (!bookstore.accountmanager.registerUser(id, password, name)){
        std::cout << "Invalid\n";
        return;
    }
}

void PasswdStatement::execute(Bookstore& bookstore,const std::string& cmd) const {
    if (!bookstore.accountmanager.changepwd(id, curpassword, newpassword, hascur)){
        std::cout << "Invalid\n";
        return;
    }
    bookstore.logmanager.addlog(cmd);
}

void UseraddStatement::execute(Bookstore& bookstore,const std::string& cmd) const {
    if (!bookstore.accountmanager.adduser(id, password, name, privilege)){
        std::cout << "Invalid\n";
        return;
    }
    bookstore.logmanager.addlog(cmd);
}

void DeleteStatement::execute(Bookstore& bookstore,const std::string& cmd) const {
    if (!bookstore.accountmanager.deleteuser(id)){
        std::cout << "Invalid\n";
        return;
    }
    bookstore.logmanager.addlog(cmd);
}

void QuitStatement::execute(Bookstore& bookstore,const std::string& cmd) const {
    while (bookstore.accountmanager.quit()){
      continue;
    }
    bookstore.getrunning() = false;
}



