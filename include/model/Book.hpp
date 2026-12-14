#ifndef BOOK_HPP
#define BOOK_HPP

#include <string>

struct Book {
    std::string ISBN;
    std::string name;
    std::string author;
    std::string keyword;
    long long price;
    int quantity;
};

#endif
