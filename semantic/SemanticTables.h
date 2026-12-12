#ifndef PASCAL_COMPILER_SYMBOLTABLE_H
#define PASCAL_COMPILER_SYMBOLTABLE_H

#include <map>
#include <string>
#include "DataType.h"

// Переменная
struct VariableInfo {
    std::string name;
    DataType type;
};

// Значение константы
struct ConstInfo {
    DataType type;
    long long intValue = 0;
    double realValue = 0;
    bool boolValue = false;
    char charValue = 0;
    std::string stringValue;
    long long enumValue = 0; // Порядковый номер (перечисление)

    // Порядковый номер значения
    long long GetOrdinal() const {
        switch (type.kind) {
            case ENUM_DT_INTEGER: return intValue;
            case ENUM_DT_BOOLEAN: return boolValue ? 1 : 0;
            case ENUM_DT_CHAR: return charValue;
            case ENUM_DT_ENUM: return enumValue;
            default: return 0;
        }
    }
};

// Информация о классе
struct ClassInfo {
    std::string name;
    std::string parentName;   // родитель
    bool isDefined = false;   // false для forward объявлений
};

class SemanticTables {
public:
    static std::map<std::string, ClassInfo> classes;
    static std::map<std::string, DataType> types; // Все известные имена типов
    static std::map<std::string, ConstInfo> constants; // Именованные константы и элементы перечислений
    static std::map<std::string, VariableInfo> globals; // Глобальные переменные

    static void RegisterBuiltinTypes() {
        types["integer"] = DataType::Integer();
        types["real"] = DataType::Real();
        types["char"] = DataType::Char();
        types["boolean"] = DataType::Boolean();
    }

    static void RegisterBuiltinConstants() {
        ConstInfo trueValue;
        trueValue.type = DataType::Boolean();
        trueValue.boolValue = true;
        constants["true"] = trueValue;

        ConstInfo falseValue;
        falseValue.type = DataType::Boolean();
        falseValue.boolValue = false;
        constants["false"] = falseValue;
    }
};


#endif //PASCAL_COMPILER_SYMBOLTABLE_H
