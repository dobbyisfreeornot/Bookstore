#include "../../include/manager/BookManage.hpp"
#include "../../include/model/Book.hpp"
#include <climits>
#include <cstring>

bool BookManager::haskeyword(const char* keywords, const std::string& target){
  std::string all = keywords;
  std::size_t start = 0;
  while (start < all.size()){
    std::size_t end = all.find('|', start);
    std::string cur;
    if (end == std::string::npos){
        cur = all.substr(start);
    }
    else {
        cur = all.substr(start, end - start);
    }
    if (cur == target){
        return true;
    }
    if (end == std::string::npos){
        break;
    }
    start = end + 1;
  }
  return false;
}
BookManager::BookManager(BookStorage& storage, AccountManager& accountmanager):
storage(storage), accountmanager(accountmanager){};
bool BookManager::show(BookFilter filter, const std::string& value, std::vector<Book>& result){
    result.clear();
    if (accountmanager.getprivilege() < 1){
        return false;
    }
    if (filter == BookFilter::ISBN){
        Book book{};
        if (storage.find(value.c_str(), book)){
            result.push_back(book);
        }
        return true;
    }
    storage.traverse([&](const Book& book) -> bool{
        switch(filter){
            case BookFilter::NONE:
            return true;
            case BookFilter::NAME:
            return std::string(book.name) == value;
            case BookFilter::AUTHOR:
            return std::string(book.author) == value;
            case BookFilter::KEYWORD:
            return haskeyword(book.keyword, value);
            default:
            return false;
        }
    },[&](const Book& book){
        result.push_back(book);
    });
    return true;
}
bool BookManager::buy(const std::string& ISBN, int quantity, long long& total){
    total = 0;
    if (accountmanager.getprivilege() < 1){
        return false;
    }
    if (ISBN.empty() || quantity <= 0){
        return false;
    }
    Book book{};
    if (!storage.find(ISBN.c_str(), book)){
        return false;
    }
    if (book.quantity < quantity){
        return false;
    }
    if (book.price < 0 || book.price > LLONG_MAX / quantity){
        return false;
    }
    total = book.price * quantity;
    book.quantity -= quantity;
    if (!storage.update(ISBN.c_str(), book)){
        total = 0;
        return false;
    }
    return true;
}
bool BookManager::selectBook(const std::string& ISBN){
    if (accountmanager.getprivilege() < 3){
        return false;
    }
    Book book{};
    if (!storage.find(ISBN.c_str(), book)){
        book = {};
        std::strcpy(book.ISBN, ISBN.c_str());
        if (!storage.insert(book)){
            return false;
        }
    }
    accountmanager.setselectedISBN(ISBN);
    return true;
}

bool BookManager::modify(const BookModify& info){
    if (accountmanager.getprivilege() < 3){
        return false;
    }
    std::string oldISBN = accountmanager.getselectedISBN();
    if (oldISBN.empty()){
        return false;
    }
    if (!info.hasauthor && !info.hasISBN && !info.haskeyword && !info.hasname && !info.hasprice){
        return false;
    }
    Book book{};
    if (!storage.find(oldISBN.c_str(), book)){
        return false;
    }
    if (info.hasISBN){
        if (info.ISBN == oldISBN){
            return false;
        }
        std::strcpy(book.ISBN, info.ISBN.c_str());
    }
    if (info.hasauthor){
        std::strcpy(book.author, info.author.c_str());
    }
    if (info.haskeyword){
        std::strcpy(book.keyword, info.keyword.c_str());
    }
    if (info.hasname){
        std::strcpy(book.name, info.name.c_str());
    }
    if (info.hasprice){
        book.price = info.price;
    }
    if (!storage.update(oldISBN.c_str(), book)){
        return false;
    }
    if (info.hasISBN){
        accountmanager.updateSelectedISBN(oldISBN,info.ISBN);
    }
    return true;
}
bool BookManager::import(int quantity){
    if (accountmanager.getprivilege() < 3){
        return false;
    }
    if (quantity <= 0){
        return false;
    }
    std::string ISBN = accountmanager.getselectedISBN();
    if (ISBN.empty()){
        return false;
    }
    Book book{};
    if (!storage.find(ISBN.c_str(), book)){
        return false;
    }
    if (book.quantity > LLONG_MAX - quantity){
        return false;
    }
    book.quantity += quantity;
    return storage.update(ISBN.c_str(), book);
}
