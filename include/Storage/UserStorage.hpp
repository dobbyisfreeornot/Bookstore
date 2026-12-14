#ifndef USERSTORAGE_HPP
#define USERSTORAGE_HPP
#include <string>
#include "../model/User.hpp"
class UserStorage{
private:
std::string filename;
public:
UserStorage(const std::string& filename);
bool finduser(const std::string& id, User& user) const;
bool adduser(const User& user);
bool modifyuser(const User& user);
bool deleteuser(const std::string& id);
};
#endif
