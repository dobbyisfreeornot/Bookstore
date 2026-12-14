#ifndef FINANCESTATEMENT_HPP
#define FINANCESTATEMENT_HPP

#include "Accountstatement.hpp"
#include "statement.hpp"

class ShowFinanceStatement : public Statement {
private:
int count;
bool hascount;
public:
ShowFinanceStatement(int num = 0, bool hascount = false):
count(num), hascount(hascount){}
void execute(Bookstore& bookstore) const override;
};

class LogStatement : public Statement {
public:
void execute(Bookstore& bookstore) const override;
};

class ReportFinanceStatement : public Statement {
public:
void execute(Bookstore& bookstore) const override;
};

class ReportEmployeeStatement : public Statement {
public:
void execute(Bookstore& bookstore) const override;
};

#endif
