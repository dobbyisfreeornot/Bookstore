#ifndef STATEMENT_HPP
#define STATEMENT_HPP

class Bookstore;
class Statement {
public:
virtual ~Statement() = default;
virtual void execute(Bookstore& bookstore) const = 0;
};

#endif


