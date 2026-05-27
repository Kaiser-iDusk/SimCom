#ifndef _PARAM_LIST_HPP
#define _PARAM_LIST_HPP

#include<string>

class ParamList {
    std::string* types;
    std::string* names;
    
    size_t capacity;
    size_t size;

    void realloc();

    public:
    ParamList();
    ~ParamList();

    size_t getSize() const;
    const std::string& typeAt(size_t idx) const;
    const std::string& nameAt(size_t idx) const;

    void push(std::string& t, std::string& n);
};

#endif