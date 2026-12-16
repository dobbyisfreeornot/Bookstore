#ifndef BOOKMANAGER_HPP
#define BOOKMANAGER_HPP
#include <string>
#include <vector>
#include "../Storage/BookStorage.hpp"
#include "AccountManager.hpp"
#include "../parser/Bookstatement.hpp"

enum class BookFilter;


class BookManager {
private:
BookStorage& storage;
AccountManager& accountmanager;
bool haskeyword(const char* keywords, const std::string& target);
public:
BookManager(BookStorage& storage, AccountManager& accountmanager);
bool show(BookFilter filter, const std::string& value, std::vector<Book>& result);
bool buy(const std::string& ISBN, int quantity, long long& total);
bool selectBook(const std::string& ISBN);
bool modify(const BookModify& info);
bool import(int quantity);
};

#endif
