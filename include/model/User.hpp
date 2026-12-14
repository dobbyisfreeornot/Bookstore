#ifndef USER_HPP
#define USER_HPP

#include <string>
struct User {
    std::string id;
    std::string password;
    std::string name;
    int privilege;
};

#endif
