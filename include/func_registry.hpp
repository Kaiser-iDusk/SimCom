#ifndef _FUNC_REGISTRY_HPP
#define _FUNC_REGISTRY_HPP

#include <string>
#include <unordered_map>
#include "ast.hpp"
#include "data_type.hpp"

struct FunctionSign {
    FunctionAST* function;
    DataType ret_type;
    DataType* param_list;
    size_t param_cnt;

    FunctionSign() : function(nullptr), ret_type(DataType::VOID), param_list(nullptr), param_cnt(0) {}

    FunctionSign(FunctionAST* func, DataType retType, DataType* pList, size_t pCnt) :
        function(func), ret_type(retType), param_list(pList), param_cnt(pCnt) {}

    FunctionSign(const FunctionSign& other) : function(other.function), ret_type(other.ret_type), param_cnt(other.param_cnt) {
        if (other.param_list) {
            param_list = new DataType[param_cnt];
            for (size_t i = 0; i < param_cnt; ++i) param_list[i] = other.param_list[i];
        } else {
            param_list = nullptr;
        }
    }

    FunctionSign& operator=(const FunctionSign& other) {
        if (this != &other) {
            function = other.function;
            ret_type = other.ret_type;
            param_cnt = other.param_cnt;
            if (param_list) delete[] param_list;
            if (other.param_list) {
                param_list = new DataType[param_cnt];
                for (size_t i = 0; i < param_cnt; ++i) param_list[i] = other.param_list[i];
            } else {
                param_list = nullptr;
            }
        }
        return *this;
    }

    ~FunctionSign() {
        if(param_list != nullptr) delete[] param_list;
    }
};

class FunctionRegistry {
    private:
    std::unordered_map<std::string, FunctionSign> registry;

    public:
    FunctionRegistry() = default;
    ~FunctionRegistry() = default;

    bool registerFunction(const std::string& name, const FunctionSign& sign);
    bool lookupFunction(const std::string& name, FunctionSign& outSign) const;
};

#endif