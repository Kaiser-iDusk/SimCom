#include "sym_table.hpp"

Environment::Environment(Environment* parentScope = nullptr) : parent(parentScope) {}

bool Environment::define(const std::string& name, const std::string& type) {
    if(bindings.find(name) != bindings.end()){
        return false;
    }
    bindings[name] = {name, type};
    return true;
}

bool Environment::lookup(const std::string& name, Symbol& outSym) {
    auto it = bindings.find(name);
    if(it != bindings.end()){
        outSym = it->second;
        return true;
    }
    if(parent != nullptr) return parent->lookup(name, outSym);
    return false;
}

Environment* Environment::getParent() const { return parent; }