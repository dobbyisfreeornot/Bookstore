#ifndef BOOKSTATEMENT_HPP
#define BOOKSTATEMENT_HPP

#include "statement.hpp"
#include <string>

enum class BookFilter {
    NONE,
    ISBN,
    NAME,
    AUTHOR,
    KEYWORD
};

struct BookModify {
    bool hasISBN = false;
    bool hasname = false;
    bool hasauthor = false;
    bool haskeyword = false;
    bool hasprice = false;
    std::string ISBN;
    std::string name;
    std::string author;
    std::string keyword;
    long long price = 0;
};

class ShowBookStatement : public Statement {
private:
BookFilter filter;
std::string value;
public:
ShowBookStatement(BookFilter type = BookFilter::NONE, const std::string& val = ""):
filter(type), value(val){}
void execute(Bookstore& bookstore,const std::string& cmd) const override;
};

class BuyStatement : public Statement {
private:
std::string ISBN;
int quantity;
public:
BuyStatement(const std::string& id, int num):
ISBN(id), quantity(num){}
void execute(Bookstore& bookstore,const std::string& cmd) const override;
};

class SelectStatement : public Statement {
private:
std::string ISBN;
public:
SelectStatement(const std::string& id): ISBN(id){};
void execute(Bookstore& bookstore,const std::string& cmd) const override;
};

class ModifyStatement : public Statement {
private:
BookModify info{};
int quantity;
public:
void setISBN (const std::string& value){
    info.ISBN = value;
    info.hasISBN = true;
}
void setname (const std::string& value){
    info.name = value;
    info.hasname = true;
}
void setauthor (const std::string& value){
    info.author = value;
    info.hasauthor = true;
}
void setkeyword (const std::string& value){
    info.keyword = value;
    info.haskeyword = true;
}
void setprice (long long value){
    info.price = value;
    info.hasprice = true;
}
void execute(Bookstore& bookstore,const std::string& cmd) const override;
};

class ImportStatement : public Statement {
private:
int quantity;
long long totalcost;
public:
ImportStatement(int num, long long cost):
quantity(num), totalcost(cost){};
void execute(Bookstore& bookstore,const std::string& cmd) const override;
};

#endif
