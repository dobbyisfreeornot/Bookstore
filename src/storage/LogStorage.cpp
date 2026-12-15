#include "../../include/Storage/LogStorage.hpp"
std::string LogStorage::getkey(const Log& record){
  std::string key = std::to_string(record.id);
  return std::string(19 - key.size(), '0') + key;
}
LogStorage::LogStorage(const std::string& headfilename, const std::string& bodyfilename):
records(headfilename, bodyfilename, getkey){}
bool LogStorage::insert(const Log& record){
    return records.insert(record);
}

