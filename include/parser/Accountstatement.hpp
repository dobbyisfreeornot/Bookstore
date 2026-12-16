#ifndef ACCOUNTSTATEMENT_HPP
#define ACCOUNTSTATEMENT_HPP

#include "statement.hpp"
#include <string>

class SuStatement : public Statement {
private:
std::string id;
std::string password;
bool haspassword;
public:
SuStatement(const std::string& id, const std::string& pwd = "", bool haspwd = false):
id(id), password(pwd), haspassword(haspwd){}
void execute(Bookstore& bookstore,const std::string& cmd) const override;
};

class LogoutStatement : public Statement {
public:
void execute(Bookstore& bookstore,const std::string& cmd) const override;
};

class RegisterStatement : public Statement {
private:
std::string id;
std::string password;
std::string name;
public:
RegisterStatement(const std::string& id, const std::string& pwd, const std::string& name):
id(id), password(pwd), name(name){}
void execute(Bookstore& bookstore,const std::string& cmd) const override;
};

class PasswdStatement : public Statement {
private:
std::string id;
std::string curpassword;
std::string newpassword;
bool hascur;
public:
PasswdStatement(const std::string& id, const std::string& curpwd = "", const std::string& newpwd = "", bool hascur = false):
id(id), curpassword(curpwd), newpassword(newpwd), hascur(hascur){}
void execute(Bookstore& bookstore,const std::string& cmd) const override;
};

class UseraddStatement : public Statement {
private:
std::string id;
std::string password;
std::string name;
int privilege;
public:
UseraddStatement(const std::string& id, const std::string& pwd, const std::string& name, int level):
id(id), password(pwd), name(name), privilege(level){}
void execute(Bookstore& bookstore,const std::string& cmd) const override;
};

class DeleteStatement : public Statement {
private:
std::string id;
public:
DeleteStatement(const std::string& id):
id(id){}
void execute(Bookstore& bookstore,const std::string& cmd) const override;
};

class QuitStatement : public Statement {
public:
void execute(Bookstore& bookstore,const std::string& cmd) const override;
};

#endif
