#include "../../include/parser/Parser.hpp"
#include "../../include/parser/Accountstatement.hpp"
#include "../../include/parser/Bookstatement.hpp"
#include "../../include/parser/Financeandlogstatement.hpp"
#include <cstddef>
#include <set>
#include <string>
#include <climits>
#include <vector>
#include <memory>

namespace{
bool splitcommand(const std::string& command, std::vector<std::string>& args){
    std::string cur;
    bool inquote = false;
    for (char c : command){
        if (c == '"' && !args.empty() && (args[0] == "show" || args[0] == "modify") &&
         (cur.compare(0, 6, "-name=") == 0 ||
        cur.compare(0, 8, "-author=") == 0 || cur.compare(0, 9, "-keyword=") == 0 )){
            inquote = !inquote;
            cur += c;
        }
        else if (c == ' ' && !inquote){
            if (!cur.empty()){
                args.push_back(cur);
                cur.clear();
            }
        }
        else{
            if (static_cast<unsigned char>(c) > 127){
                return false;
            }
            cur += c;
        }
    }
    if (inquote){
        return false;
    }
    if (!cur.empty()){
        args.push_back(cur);
    }
    return true;
}

bool isDigits(const std::string& s){
    if (s.empty()){
        return false;
    }
    for (char c : s) {
        if (c < '0' || c > '9'){
            return false;
        }
    }
    return true;
}

bool ispositive(const std::string& s){
    if (!isDigits(s) || s.size() > 10){
        return false;
    }
    try{
        long long value = std::stoll(s);
        return value > 0 && value <= INT_MAX;
    }catch(...){
        return false;
    }
}

bool isnotnegetive(const std::string& s){
    if (!isDigits(s) || s.size() > 10){
        return false;
    }
    try{
        long long value = std::stoll(s);
        return value >= 0 && value <= INT_MAX;
    }catch(...){
        return false;
    }
}

bool isMoney(const std::string& s){
    if (s.empty() || s.size() > 13) return false;
    bool hasdot= false;
    int d = 0;
    for (char c : s){
        if (c >= '0' && c <= '9'){
            if (hasdot) ++d;
        }
        else if (c == '.' && !hasdot){
            hasdot = true;
        }
        else {
            return false;
        }
    }
    if (s[0] < '0' || s[0] > '9') return false;
    if (hasdot && (d == 0 || d > 2)){
        return false;
    }
    return true;
}

bool parseMoney(const std::string& s, long long& result){
    if (!isMoney(s)){
        return false;
    }
    std::size_t dot = s.find('.');
    std::string a = s.substr(0, dot);
    std::string b;
    if (dot != std::string::npos){
        b = s.substr(dot + 1);
    }
    if (b.empty()){
        b = "00";
    }
    else if (b.size() == 1){
        b += '0';
    }
    try{
        long long yuan = std::stoll(a);
        long long fen = std::stoll(b);
        if (yuan > (LLONG_MAX - fen) / 100){
            return false;
        }
        result = yuan * 100 + fen;
        return true;
    } catch(...){
        return false;
    }
}

bool isID(const std::string& s){
    if (s.empty() || s.size() > 30) return false;
    for (char c : s){
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_')){
            return false;
        }
    }
    return true;
}

bool isprintable(const std::string& s, std::size_t max, bool allowquote = true){
    if (s.empty() || s.size() > max){
        return false;
    }
    for (unsigned char c : s){
        if (c <= 32 || c > 126) return false;
        if (!allowquote && c == '"'){
            return false;
        }
    }
    return true;
}

bool getquoted(const std::string& arg, const std::string& pre, std::string& value){
    if (arg.compare(0, pre.size(), pre) != 0){
        return false;
    }
    std::string raw = arg.substr(pre.size());
    if (raw.size() < 2 || raw.front() != '"' || raw.back() != '"'){
        return false;
    }
    value = raw.substr(1, raw.size() - 2);
    return !raw.empty();
}

bool isISBN(const std::string& s){
    return isprintable(s, 20);
}

bool modifykeyword(const std::string &all){
    std::set<std::string> keywords;
    std::size_t start = 0;
    while (start < all.size()){
    std::size_t end = all.find('|', start);
    std::string cur;
    if (end == std::string::npos){
        cur = all.substr(start);
    }
    else {
        cur = all.substr(start, end - start);
    }
    if (!keywords.insert(cur).second){
        return false;
    }
    if (end == std::string::npos){
        break;
    }
    start = end + 1;
  }
  return true;
}

bool iskeyword(const std::string& s){
    if (!isprintable(s, 60, false)) return false;
    std::vector<std::string> keywords;
    std::string cur;
    for (char c : s){
        if (c == '|'){
            if (cur.empty()) return false;
            for (const auto& keyword : keywords){
                if (keyword == cur) return false;
            }
            keywords.push_back(cur);
            cur.clear();
        }
        else{
            cur += c;
        }
    }
    if (cur.empty()) return false;
    for (const auto& keyword : keywords){
        if (keyword == cur) return false;
    }
    return true;
}

}

std::unique_ptr<Statement> Parser::parse(const std::string& command){
    std::vector<std::string> args;
    if (!splitcommand(command, args)){
        return nullptr;
    }
    if (args.empty()){
        return nullptr;
    }
    const std::string& cmd = args[0];
    int n = args.size();
    if (cmd == "quit" || cmd == "exit"){
        if (n != 1) return nullptr;
        return std::make_unique<QuitStatement>();
    }
    if (cmd == "su"){
        if (n != 2 && n != 3){
            return nullptr;
        }
        if (!isID(args[1])) return nullptr;
        if (n == 2){
            return std::make_unique<SuStatement>(args[1], "", false);
        }
        if (!isID(args[2])) return nullptr;
        return std::make_unique<SuStatement>(args[1], args[2], true);
    }
    if (cmd == "logout"){
        if (n != 1) return nullptr;
        return std::make_unique<LogoutStatement>();
    }
    if (cmd == "register"){
        if (n != 4) return nullptr;
        if (!isID(args[1]) || !isID(args[2]) || !isprintable(args[3], 30)){
            return nullptr;
        }
        return std::make_unique<RegisterStatement>(args[1], args[2], args[3]);
    }
    if (cmd == "passwd"){
        if (n != 3 && n != 4) return nullptr;
        if (!isID(args[1])) return nullptr;
        if (n == 3){
            if (!isID(args[2])) return nullptr;
            return std::make_unique<PasswdStatement>(args[1], "", args[2], false);
        }
        if (!isID(args[2]) || !isID(args[3])){
            return nullptr;
        }
        return std::make_unique<PasswdStatement>(args[1], args[2], args[3], true);
    }
    if (cmd == "useradd"){
        if (n != 5) return nullptr;
        if (!isID(args[1]) || !isID(args[2]) || !isDigits(args[3]) || args[3].size() != 1 || !isprintable(args[4], 30)){
            return nullptr;
        }
        int privilege = args[3][0] - '0';
        if (privilege != 1 && privilege != 3 && privilege != 7){
            return nullptr;
        }
        return std::make_unique<UseraddStatement>(args[1], args[2], args[4], privilege);
    }
    if (cmd == "delete"){
        if (n != 2 || !isID(args[1])){
            return nullptr;
        }
        return std::make_unique<DeleteStatement>(args[1]);
    }
    if (cmd == "show" && n >= 2 && args[1] == "finance"){
        if (n == 2){
            return std::make_unique<ShowFinanceStatement>();
        }
        if (n == 3 && isnotnegetive(args[2])){
            return std::make_unique<ShowFinanceStatement>(std::stoi(args[2]), true);
        }
        return nullptr;
    }
    if (cmd == "show"){
        if (n == 1){
            return std::make_unique<ShowBookStatement>();
        }
        if (n != 2) return nullptr;
        std::string value;
        if (args[1].compare(0, 6, "-ISBN=") == 0){
            value = args[1].substr(6);
            if (!isISBN(value)) return nullptr;
            return std::make_unique<ShowBookStatement>(BookFilter::ISBN, value);
        }
        if (getquoted(args[1], "-name=", value)){
            if (!isprintable(value, 60, false)) return nullptr;
            return std::make_unique<ShowBookStatement>(BookFilter::NAME, value);
        }
        if (getquoted(args[1], "-author=", value)){
            if (!isprintable(value, 60, false)) return nullptr;
            return std::make_unique<ShowBookStatement>(BookFilter::AUTHOR, value);
        }
        if (getquoted(args[1], "-keyword=", value)){
            if (!isprintable(value, 60, false) || value.find('|') != std::string::npos) return nullptr;
            return std::make_unique<ShowBookStatement>(BookFilter::KEYWORD, value);
        }
        return nullptr;
    }
    if (cmd == "buy"){
        if (n != 3 || !isISBN(args[1]) || !ispositive(args[2])){
            return nullptr;
        }
        return std::make_unique<BuyStatement>(args[1], std::stoi(args[2]));
    }
    if (cmd == "select"){
        if (n != 2 || !isISBN(args[1])){
            return nullptr;
        }
        return std::make_unique<SelectStatement>(args[1]);
    }
    if (cmd == "modify"){
        if (n < 2) return nullptr;
        auto statement = std::make_unique<ModifyStatement>();
        bool hasISBN = false;
        bool hasname = false;
        bool hasauthor = false;
        bool haskeyword = false;
        bool hasprice = false;
        for (int i = 1; i < n; ++i){
            std::string value;
            if (args[i].compare(0, 6, "-ISBN=") == 0){
                if (hasISBN) return nullptr;
                value = args[i].substr(6);
                if (!isISBN(value)) return nullptr;
                statement->setISBN(value);
                hasISBN = true;
            }
            else if (getquoted(args[i], "-name=", value)){
                if (hasname) return nullptr;
                if (!isprintable(value, 60, false)) return nullptr;
                statement->setname(value);
                hasname = true;
            }
            else if (getquoted(args[i], "-author=", value)){
                if (hasauthor || !isprintable(value, 60, false)) return nullptr;
                statement->setauthor(value);
                hasauthor = true;
            }
            else if (getquoted(args[i], "-keyword=", value)){
                if (haskeyword || !isprintable(value, 60, false) || !iskeyword(value) || !modifykeyword(value)) return nullptr;
                statement->setkeyword(value);
                haskeyword = true;
            }
            else if (args[i].compare(0, 7, "-price=") == 0){
                if (hasprice) return nullptr;
                value = args[i].substr(7);
                long long price;
                if (!parseMoney(value, price)) return nullptr;
                statement->setprice(price);
                hasprice = true;
            }
            else{
                return nullptr;
            }
        }
        return statement;
    }
    if (cmd == "import"){
        if (n != 3 || !ispositive(args[1])){
            return nullptr;
        }
        long long totalcost;
        if (!parseMoney(args[2], totalcost) || totalcost <= 0){
            return nullptr;
        }
        return std::make_unique<ImportStatement>(std::stoi(args[1]), totalcost);
    }
    if (cmd == "log"){
        if (n != 1) return nullptr;
        return std::make_unique<LogStatement>();
    }
    if (cmd == "report"){
        if (n != 2) return nullptr;
        if (args[1] == "finance"){
            return std::make_unique<ReportFinanceStatement>();
        }
        if (args[1] == "employee"){
            return std::make_unique<ReportEmployeeStatement>();
        }
        return nullptr;
    }
    return nullptr;
}
