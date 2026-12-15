#include "../../include/Storage/FinanceStorage.hpp"
std::string FinanceStorage::getkey(const Transaction& record){
  std::string key = std::to_string(record.id);
  return std::string(19 - key.size(), '0') + key;
}
FinanceStorage::FinanceStorage(const std::string& headfilename, const std::string& bodyfilename):
records(headfilename, bodyfilename, getkey){}
bool FinanceStorage::insert(const Transaction& record){
    return records.insert(record);
}
