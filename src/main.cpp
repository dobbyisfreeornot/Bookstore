#include "../include/Bookstore.hpp"
#include "../include/parser/Parser.hpp"
#include <string>
#include <iostream>
int main(){
    Bookstore bookstore;
    Parser parser;
    std::string cmd;
    while (std::getline(std::cin, cmd)){
        if (cmd.empty()){
            continue;
        }
        auto statement = parser.parse(cmd);
        if (statement == nullptr){
            std::cout << "Invalid\n";
            continue;
        }
        statement->execute(bookstore, cmd);
    }
    return 0;
}
