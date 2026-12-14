#ifndef BOOKSTORE_HPP
#define BOOKSTORE_HPP
#include "manager/AccountManager.hpp"
#include "manager/BookManage.hpp"
#include "manager/LogManager.hpp"

class Bookstore{
private:
UserStorage userstorage;
AccountManager accountmanager;
BookManager bookmanager;
FinanceManager financemanager;
};

#endif
