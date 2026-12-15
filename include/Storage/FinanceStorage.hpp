#ifndef FINANCE_HPP
#define FINANCE_HPP
#include "../model/Transaction.hpp"
#include "BLocklist.hpp"
#include <string>

class FinanceStorage{
private:
BlockList<Transaction> records;
static std::string getkey(const Transaction& record);
public:
FinanceStorage(const std::string& headfilename, const std::string& bodyfilename);
bool insert(const Transaction& record);
template<class Match, class Visit>
void traverse(Match match, Visit visit){
    records.traverse(match, visit);
}
};

#endif
