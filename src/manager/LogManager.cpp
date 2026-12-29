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
    std::cout << "========== 系统操作日志 ==========\n";
    std::cout << "编号\t用户\t权限\t操作\n";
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
bool LogManager::reportemployees(const std::vector<std::pair<std::string, std::string>>& employees){
    if (accountmanager.getprivilege() < 7){
        return false;
    }
    std::vector<int> counts(employees.size(), 0);
    std::vector<std::vector<Log>> records(employees.size());
    storage.traverse([](const Log&){
        return true;
    }, [&](const Log& record){
        for (std::size_t i = 0; i < employees.size(); ++i){
            if (employees[i].first == record.userid){
                ++counts[i];
                records[i].push_back(record);
                break;
            }
        }
    });
    std::cout << "================== 员工工作情况表 ==================\n";
    std::cout << "工号\t姓名\t操作次数\n";
    for (std::size_t i = 0; i < employees.size(); ++i){
        std::cout << employees[i].first << '\t' << employees[i].second << '\t' << counts[i] << '\n';
    }
    std::cout << "----------------------------------------------------\n";
    std::cout << "操作明细:\n";
    for (std::size_t i = 0; i < employees.size(); ++i){
        std::cout << "[" << employees[i].first << "] " << employees[i].second << '\n';
        if (records[i].empty()){
            std::cout << "(无操作记录)\n";
        }
        for (const auto& record : records[i]){
            std::cout << "#" << record.id << "  " << record.cmd << '\n';
        }
    }
    std::cout << "====================================================\n";
    return true;
}
