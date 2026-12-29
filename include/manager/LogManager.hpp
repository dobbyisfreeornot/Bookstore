#ifndef LOGMANAGER_HPP
#define LOGMANAGER_HPP
#include "../Storage/LogStorage.hpp"
#include "AccountManager.hpp"
#include <string>
#include <utility>
#include <vector>

class LogManager {
private:
LogStorage& storage;
AccountManager& accountmanager;
long long nextid = 1;
public:
LogManager(LogStorage& storage, AccountManager& accountmanager);
bool showlogs();
bool addlog(const std::string& cmd);
bool reportemployees(const std::vector<std::pair<std::string, std::string>>& employees);
};

#endif
