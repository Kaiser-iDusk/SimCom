#ifndef _SYM_TABLE_HPP
#define _SYM_TABLE_HPP

#include <string>
#include <unordered_map>
#include <iostream>

struct Symbol{
    std::string name;
    std::string type;
};

class Environment{
    private:
    std::unordered_map<std::string, Symbol> bindings;
    Environment* parent;

    public:
    explicit Environment(Environment* parentScope);
    bool define(const std::string& name, const std::string& type);
    bool lookup(const std::string& name, Symbol& outSym);
    Environment* getParent() const;
};

#endif