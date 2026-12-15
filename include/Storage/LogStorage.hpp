#ifndef LOGSTORAGE_HPP
#define LOGSTORAGE_HPP
#include "../model/Log.hpp"
#include "BLocklist.hpp"
#include <string>

class LogStorage{
private:
BlockList<Log> records;
static std::string getkey(const Log& record);
public:
LogStorage(const std::string& headfilename, const std::string& bodyfilename);
bool insert(const Log& record);
template<class Match, class Visit>
void traverse(Match match, Visit visit){
    records.traverse(match, visit);
}
};
#endif
