#ifndef PASCAL_COMPILER_SYMBOLTABLE_H
#define PASCAL_COMPILER_SYMBOLTABLE_H

#include <map>
#include <string>
#include "DataType.h"

// Информация о классе
struct ClassInfo {
    std::string name;
    std::string parentName;   // родитель
    bool isDefined = false;   // false для forward объявлений
};

class SymbolTable {
public:
    static std::map<std::string, ClassInfo> classes;
    static std::map<std::string, DataType> types; // Все известные имена типов

    static void RegisterBuiltinTypes() {
        types["integer"] = DataType::Integer();
        types["real"] = DataType::Real();
        types["char"] = DataType::Char();
        types["boolean"] = DataType::Boolean();
    }
};


#endif //PASCAL_COMPILER_SYMBOLTABLE_H
