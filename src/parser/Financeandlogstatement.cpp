#include "../../include/parser/Financeandlogstatement.hpp"
#include "../../include/Bookstore.hpp"
#include <iostream>
#include <iomanip>
#include <utility>
#include <vector>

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
    std::cout << "+ " << income / 100 << '.' << std::setw(2) << std::setfill('0') << income % 100 <<
    " - " << expense / 100 << '.' << std::setw(2) << std::setfill('0') << expense % 100 << '\n';
    bookstore.logmanager.addlog(cmd);
}

void LogStatement::execute(Bookstore& bookstore, const std::string& cmd) const {
    if (!bookstore.logmanager.showlogs()){
        std::cout << "Invalid\n";
        return;
    }
    if (!bookstore.financemanager.report()){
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
    std::vector<std::pair<std::string, std::string>> employees;
    if (!bookstore.accountmanager.showemployee(employees)){
        std::cout << "Invalid\n";
        return;
    }
    if (!bookstore.logmanager.reportemployees(employees)){
        std::cout << "Invalid\n";
        return;
    }
    bookstore.logmanager.addlog(cmd);
}


