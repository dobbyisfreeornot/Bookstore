#include "../../include/manager/LogManager.hpp"
#include <climits>
#include <cstring>
#include <iostream>

LogManager::LogManager(LogStorage& storage, AccountManager& accountmanager):
storage(storage), accountmanager(accountmanager){
    storage.traverse([](const Log&){
        return true;
    },[&](const Log& record){
        if (record.id >= nextid && record.id < LLONG_MAX){
            nextid = record.id + 1;
        }
    });
}
bool LogManager::showlogs(){
    if (accountmanager.getprivilege() < 7){
        return false;
    }
    storage.traverse([](const Log&){
        return true;
    }, [](const Log& record){
        std::cout << record.id << '\t' << record.userid << '\t' << record.privilege << '\t' << record.cmd << '\n';
    });
    return true;
}
bool LogManager::addlog(const std::string& cmd){
    if (!accountmanager.isLogged()){
        return false;
    }
    std::string userid = accountmanager.getID();
    Log record{};
    record.id = nextid;
    record.privilege = accountmanager.getprivilege();
    std::strncpy(record.userid, userid.c_str(),sizeof(record.userid) - 1);
    std::strncpy(record.cmd, cmd.c_str(), sizeof(record.cmd) - 1);
    if (!storage.insert(record)){
        return false;
    }
    ++nextid;
    return true;
}
