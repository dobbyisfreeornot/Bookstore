#ifndef FINANCEMANAGER_HPP
#define FINANCEMANAGER_HPP
#include "../Storage/FinanceStorage.hpp"
#include "AccountManager.hpp"

class FinanceManager{
private:
FinanceStorage& storage;
AccountManager& accountmanager;
long long nextid = 1;
public:
static constexpr int INCOME = 1;
static constexpr int EXPENSE = 2;
FinanceManager(FinanceStorage& storage, AccountManager& accountmanager);
bool show(int count, bool hascount, long long& income, long long& expense, bool& empty);
bool addincome(long long amount);
bool addexpense(long long amount);
bool report();
};

#endif
