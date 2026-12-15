#ifndef BOOKSTORAGE_HPP
#define BOOKSTORAGE_HPP
#include "../model/Book.hpp"
#include "BLocklist.hpp"
#include <string>

class BookStorage{
private:
BlockList<Book> books;
static std::string getkey(const Book& book);
public:
BookStorage(const std::string& headfilename, const std::string& bodyfilename);
bool insert(const Book& book);
bool find(const char* ISBN, Book& result);
bool update(const char* oldISBN, const Book& book);
bool remove(const char* ISBN);
template<class Match, class Visit>
void traverse(Match match, Visit visit){
    books.traverse(match, visit);
}
};

#endif
