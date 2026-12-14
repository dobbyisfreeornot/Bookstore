#ifndef PARSER_HPP
#define PARSER_HPP


#include <string>
#include <memory>

class Statement;
class Parser {
public:
std::unique_ptr<Statement> parse(const std::string& command);
};

#endif
