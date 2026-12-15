#ifndef USER_HPP
#define USER_HPP

#include <string>
struct User {
    char id[31];
    char password[31];
    char name[31];
    int privilege;
};

#endif
