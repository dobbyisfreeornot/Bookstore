#include "../../include/manager/FinanceManager.hpp"
#include <climits>
#include <iostream>
#include <iomanip>

namespace {
void printmoney(long long cents){
    if (cents < 0){
        std::cout << '-';
        cents = -cents;
    }
    std::cout << cents / 100 << '.' << std::setw(2) << std::setfill('0') << cents % 100;
}
}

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
    long long income = 0;
    long long expense = 0;
    long long count = 0;
    std::cout << "================ 财务报表 ================\n";
    std::cout << "笔数\t类型\t金额\n";
    storage.traverse([](const Transaction&){
        return true;
    }, [&](const Transaction& record){
        ++count;
        std::cout << record.id << '\t';
        if (record.type == INCOME){
            income += record.amount;
            std::cout << "收入\t";
        }
        else {
            expense += record.amount;
            std::cout << "支出\t-";
        }
        printmoney(record.amount);
        std::cout << '\n';
    });
    std::cout << "------------------------------------------\n";
    std::cout << "交易总数: " << count << '\n';
    std::cout << "总收入: ";
    printmoney(income);
    std::cout << "    总支出: ";
    printmoney(expense);
    std::cout << "    净额: ";
    printmoney(income - expense);
    std::cout << "\n==========================================\n";
    return true;
}
