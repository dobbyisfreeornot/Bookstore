#include "../../include/manager/FinanceManager.hpp"
#include <climits>
#include <iostream>
#include <iomanip>

FinanceManager::FinanceManager(FinanceStorage& storage, AccountManager& accountmanager):
storage(storage), accountmanager(accountmanager){
    storage.traverse([](const Transaction&){
        return true;
    },[&](const Transaction& record){
        if (record.id >= nextid && record.id < LLONG_MAX){
            nextid = record.id + 1;
        }
    });
}
bool FinanceManager::show(int count, bool hascount, long long& income, long long& expense, bool& empty){
    income = 0;
    expense = 0;
    empty = false;
    if (accountmanager.getprivilege() < 7 || count < 0){
        return false;
    }
    long long totalcount = nextid - 1;
    if (hascount && count > totalcount){
        return false;
    }
    if (hascount && count == 0){
        empty = true;
        return true;
    }
    long long start = 0;
    if (hascount){
        start = totalcount - count;
    }
    long long index = 0;
    storage.traverse([](const Transaction&){
        return true;
    }, [&](const Transaction& record){
        if (index >= start){
            if (record.type == INCOME){
                income += record.amount;
            }
            else if (record.type == EXPENSE){
                expense += record.amount;
            }
        }
        ++index;
    });
    return true;
}
bool FinanceManager::addincome(long long amount){
    if (accountmanager.getprivilege() < 1 || amount < 0){
        return false;
    }
    if (amount == 0){
        return true;
    }
    if (nextid == LLONG_MAX){
        return false;
    }
    Transaction record{};
    record.id = nextid;
    record.amount = amount;
    record.type = INCOME;
    if (!storage.insert(record)){
        return false;
    }
    ++nextid;
    return true;
}
bool FinanceManager::addexpense(long long amount){
    if (accountmanager.getprivilege() < 3 || amount <= 0){
        return false;
    }
     if (nextid == LLONG_MAX){
        return false;
    }
    Transaction record{};
    record.id = nextid;
    record.amount = amount;
    record.type = EXPENSE;
    if (!storage.insert(record)){
        return false;
    }
    ++nextid;
    return true;
}
bool FinanceManager::report(){
    if (accountmanager.getprivilege() < 7){
        return false;
    }
    storage.traverse([](const Transaction&){
        return true;
    }, [](const Transaction& record){
        std::cout << record.id << '\t';
        if (record.type == INCOME){
            std::cout << "+";
        }
        else {
            std::cout << "-";
        }
        std::cout << std::fixed << std::setprecision(2) <<
        static_cast<double>(record.amount) / 100 << '\n';
    });
    return true;
}
