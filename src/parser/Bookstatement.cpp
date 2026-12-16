#include "../../include/parser/Bookstatement.hpp"
#include "../../include/Bookstore.hpp"
#include <iomanip>
#include <iostream>

void ShowBookStatement::execute(Bookstore& bookstore,const std::string& cmd) const {
    std::vector<Book> result;
    if (!bookstore.bookmanager.show(filter,value, result)){
        std::cout << "Invalid\n";
        return;
    }
    if (result.empty()){
        std::cout << '\n';
    }
    for (const auto& book : result){
        std::cout << book.ISBN << '\t' << book.name << '\t' << book.author <<
        '\t' << book.keyword << '\t' << std::fixed << std::setprecision(2) <<
        static_cast<double>(book.price) / 100 << '\t' << book.quantity << '\n';
    }
    bookstore.logmanager.addlog(cmd);
}

void BuyStatement::execute(Bookstore& bookstore,const std::string& cmd) const {
    long long total;
    if (!bookstore.bookmanager.buy(ISBN, quantity, total)){
        std::cout << "Invalid\n";
        return;
    }
    if (!bookstore.financemanager.addincome(total)){
        std::cout << "Invalid\n";
        return;
    }
    std::cout << std::fixed << std::setprecision(2) <<
        static_cast<double>(total) / 100 <<  '\n';
    bookstore.logmanager.addlog(cmd);
}

void SelectStatement::execute(Bookstore& bookstore,const std::string& cmd) const {
    if (!bookstore.bookmanager.selectBook(ISBN)){
        std::cout << "Invalid\n";
        return;
    }
    bookstore.logmanager.addlog(cmd);
}

void ModifyStatement::execute(Bookstore& bookstore,const std::string& cmd) const {
    if (!bookstore.bookmanager.modify(info)){
        std::cout << "Invalid\n";
        return;
    }
    bookstore.logmanager.addlog(cmd);
}

void ImportStatement::execute(Bookstore& bookstore,const std::string& cmd) const {
    if (!bookstore.bookmanager.import(quantity)){
        std::cout << "Invalid\n";
        return;
    }
    if (!bookstore.financemanager.addexpense(totalcost)){
        std::cout << "Invalid\n";
        return;
    }
    bookstore.logmanager.addlog(cmd);
}


