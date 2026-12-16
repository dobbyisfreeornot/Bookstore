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
        std::size_t pos = 0;
        while (bookstore.getrunning()){
            std::size_t cr = cmd.find('\r', pos);
            std::string line = cmd.substr(pos, cr == std::string::npos? std::string::npos : cr - pos);
            if (line.find_first_not_of(' ') != std::string::npos){
                auto statement = parser.parse(line);
                if (statement == nullptr){
                    std::cout << "Invalid\n";
                }
                else{
                    statement->execute(bookstore, line);
                }
            }
            if (cr == std::string::npos){
                break;
            }
            pos = cr + 1;
        }
    }
    return 0;
}
