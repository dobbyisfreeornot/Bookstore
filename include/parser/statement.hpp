#ifndef STATEMENT_HPP
#define STATEMENT_HPP
#include <string>

class Bookstore;
class Statement {
public:
virtual ~Statement() = default;
virtual void execute(Bookstore& bookstore, const std::string& cmd) const = 0;
};

#endif


