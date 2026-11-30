#ifndef PASCAL_COMPILER_SYMBOLTABLE_H
#define PASCAL_COMPILER_SYMBOLTABLE_H

#include <map>
#include <string>

// Информация о классе
struct ClassInfo {
    std::string name;
    std::string parentName;   // родитель
    bool isDefined = false;   // false для forward объявлений
};

class SymbolTable {
public:
    static std::map<std::string, ClassInfo> classes;
};


#endif //PASCAL_COMPILER_SYMBOLTABLE_H
