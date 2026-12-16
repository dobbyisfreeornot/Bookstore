#include "../include/Bookstore.hpp"
#include "../include/parser/Parser.hpp"
#include <string>
#include <iostream>
int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    Bookstore bookstore;
    Parser parser;
    std::string cmd;
    while (std::getline(std::cin, cmd) && bookstore.getrunning()){
        if (cmd.find_first_not_of(" \t\r") == std::string::npos){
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
