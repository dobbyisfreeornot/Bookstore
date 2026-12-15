#ifndef USERSTORAGE_HPP
#define USERSTORAGE_HPP
#include <string>
#include "../model/User.hpp"
#include "BLocklist.hpp"
class UserStorage{
private:
BlockList<User> users;
static std::string getkey(const User& user);
public:
UserStorage(const std::string& headfilename, const std::string& bodyfilename);
bool find(const char* id, User& result) ;
bool insert(const User& user);
bool update(const char* oldid, const User& user);
bool remove(const char* id);
template<class Match, class Visit>
void traverse(Match match, Visit visit){
    users.traverse(match, visit);
}
};
#endif
