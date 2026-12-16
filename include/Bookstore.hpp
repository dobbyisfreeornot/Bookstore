#ifndef BOOKSTORE_HPP
#define BOOKSTORE_HPP
#include "Storage/BookStorage.hpp"
#include "Storage/FinanceStorage.hpp"
#include "Storage/LogStorage.hpp"
#include "manager/AccountManager.hpp"
#include "manager/BookManage.hpp"
#include "manager/FinanceManager.hpp"
#include "manager/LogManager.hpp"

class Bookstore{
private:
bool running = true;
UserStorage userstorage;
BookStorage bookstorage;
FinanceStorage financestorage;
LogStorage logstorage;
public:
AccountManager accountmanager;
BookManager bookmanager;
FinanceManager financemanager;
LogManager logmanager;
Bookstore();
bool& getrunning(){
    return running;
}
};

#endif
