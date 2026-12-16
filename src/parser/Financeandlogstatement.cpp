#include "../../include/parser/Financeandlogstatement.hpp"
#include "../../include/Bookstore.hpp"
#include <iostream>
#include <iostream>

void ShowFinanceStatement::execute(Bookstore& bookstore, const std::string& cmd) const {
    long long income = 0;
    long long expense = 0;
    bool empty = false;
    if (!bookstore.financemanager.show(count, hascount, income, expense, empty)){
        std::cout << "Invalid\n";
        return;
    }
    if (empty){
        std::cout << '\n';
        return;
    }
    std::cout << "+ " << std::fixed << std::setprecision(2) <<
        static_cast<double>(income) / 100 << " - " << std::fixed << std::setprecision(2) <<
        static_cast<double>(expense) / 100 << '\n';
    bookstore.logmanager.addlog(cmd);
}

void LogStatement::execute(Bookstore& bookstore, const std::string& cmd) const {
    if (!bookstore.logmanager.showlogs()){
        std::cout << "Invalid\n";
        return;
    }
    bookstore.logmanager.addlog(cmd);
}
void ReportFinanceStatement::execute(Bookstore& bookstore, const std::string& cmd) const {
    if (!bookstore.financemanager.report()){
        std::cout << "Invalid\n";
        return;
    }
    bookstore.logmanager.addlog(cmd);
}
void ReportEmployeeStatement::execute(Bookstore& bookstore, const std::string& cmd) const {
    if (!bookstore.accountmanager.showemployee()){
        std::cout << "Invalid\n";
    }
}


