#include "../../include/Storage/BookStorage.hpp"
std::string BookStorage::getkey(const Book& book){
  return std::string(book.ISBN);
}
BookStorage::BookStorage(const std::string& headfilename, const std::string& bodyfilename):
books(headfilename, bodyfilename, getkey){}
bool BookStorage::insert(const Book& book){
    return books.insert(book);
}
bool BookStorage::find(const char* ISBN, Book& result){
    return books.find(ISBN, result);
}
bool BookStorage::update(const char* oldISBN, const Book& book){
    return books.update(oldISBN, book);
}
bool BookStorage::remove(const char* ISBN){
    return books.remove(ISBN);
}

