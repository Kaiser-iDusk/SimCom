#include "func_registry.hpp"

bool FunctionRegistry::registerFunction(const std::string& name, const FunctionSign& sign){
    auto it = registry.find(name);
    if(it != registry.end()){
        return false;
    }
    registry.insert({name, sign});
    return true;
}
bool FunctionRegistry::lookupFunction(const std::string& name, FunctionSign& outSign) const {
    auto it = registry.find(name);

    if(it == registry.end()){
        return false;
    }
    outSign = it->second;
    return true;
}