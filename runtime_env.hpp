#ifndef _RUNTIME_ENV_HPP
#define _RUNTIME_ENV_HPP

#include <string>
#include <iostream>
#include <unordered_map>

class RunTimeEnv{
    private:
    std::unordered_map<std::string, int> vars;
    RunTimeEnv* parent;

    public:
    explicit RunTimeEnv(RunTimeEnv* par = nullptr) : parent(par) {}
    
    void assign(const std::string& name, const int val);
    void define(const std::string& name, int init_val);
    int lookup(const std::string& name);
    RunTimeEnv* getParent() const;
};

#endif