#ifndef BOOK_HPP
#define BOOK_HPP

#include <string>

struct Book {
    char ISBN[21];
    char name[61];
    char author[61];
    char keyword[61];
    long long price;
    long long quantity;
};

#endif
