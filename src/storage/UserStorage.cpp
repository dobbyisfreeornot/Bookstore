#include "../../include/Storage/UserStorage.hpp"
std::string UserStorage::getkey(const User& user){
  return std::string(user.id);
}
UserStorage::UserStorage(const std::string& headfilename, const std::string& bodyfilename):
users(headfilename, bodyfilename, getkey){}
bool UserStorage::insert(const User& book){
    return users.insert(book);
}
bool UserStorage::find(const char* id, User& result) {
    return users.find(id, result);
}
bool UserStorage::update(const char* oldISBN, const User& book){
    return users.update(oldISBN, book);
}
bool UserStorage::remove(const char* id){
    return users.remove(id);
}
