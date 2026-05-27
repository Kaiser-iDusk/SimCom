#include "runtime_env.hpp"

#define EXIT_SUCCESS 0
#define EXIT_FAILURE 1

void RunTimeEnv::assign(const std::string& name, const int val) {
    if(vars.find(name) != vars.end()) {
        vars[name] = val;
        return;
    }

    if(parent != nullptr) {
        parent->assign(name, val);
        return;
    }

    vars[name] = val;
}

void RunTimeEnv::define(const std::string& name, const int init_val) {
    vars[name] = init_val;
}

int RunTimeEnv::lookup(const std::string& name){
    auto it = vars.find(name);

    if(it != vars.end()) {
        return it->second;
    }
    if(parent){
        return parent->lookup(name);
    }

    std::cerr << "Runtime Error: Variable " << name << " missing from memory.\n";
    exit(EXIT_FAILURE);
}

RunTimeEnv* RunTimeEnv::getParent() const {
    return parent;
}