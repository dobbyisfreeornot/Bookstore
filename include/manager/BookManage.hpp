#ifndef BOOKMANAGER_HPP
#define BOOKMANAGER_HPP
#include <string>
#include "../Storage/BookStorage.hpp"

enum class BookFilter;

class BookManager {
private:
BookStorage& storage;
public:
BookManager(BookStorage& storage);
bool addbook();

}
