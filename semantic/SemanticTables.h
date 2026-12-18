#ifndef PASCAL_COMPILER_SYMBOLTABLE_H
#define PASCAL_COMPILER_SYMBOLTABLE_H

#include <map>
#include <string>
#include "DataType.h"

class ExprNode;
class SubroutineNode;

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

// Способ передачи параметра
enum PassMode {
    ENUM_PASS_VALUE,    // по значению
    ENUM_PASS_VAR,      // по ссылке
    ENUM_PASS_CONST     // константный
};

// Один параметр
struct ParamInfo {
    std::string name;
    DataType type;
    PassMode mode = ENUM_PASS_VALUE;
    ExprNode* defaultValue = nullptr; // значение по умолчанию - nullptr если не задано
};

// Локальная переменная подпрограммы (self, параметр, result...)
struct LocalInfo {
    std::string name;
    DataType type;
    int slot = 0;                       // номер в локальных переменных JVM
    PassMode mode = ENUM_PASS_VALUE;    // способ передачи (для параметров)
    bool isParam = false;
};

// Вид подпрограммы
enum SubroutineKind {
    ENUM_KIND_PROCEDURE,
    ENUM_KIND_FUNCTION,
    ENUM_KIND_CONSTRUCTOR,
    ENUM_KIND_DESTRUCTOR
};

// Подпрограмма
struct FunctionInfo {
    std::string name;
    int line = 0;       // положение объявления (для ошибок)
    int column = 0;
    DataType returnType;    // voi у процедуры
    std::vector<ParamInfo> params;
    bool hasBody = false;   // тело уже встретилось
    SubroutineKind kind = ENUM_KIND_PROCEDURE;
    bool isVirtual = false;     // только для методов
    bool isOverride = false;
    bool isAbstract = false;
    bool isGenerated = false; // Создан по умолчанию (конструктор)
    SubroutineNode* node = nullptr; // реализация подпрограммы с телом (null пока тела нет)

    std::vector<LocalInfo> locals;  // таблица локальных переменных

    // Совпадают ли сигнатуры
    bool SameSignature(const FunctionInfo& other) const {
        if (returnType != other.returnType) return false;
        if (params.size() != other.params.size()) return false;
        for (int i = 0; i < params.size(); i++) {
            if (params[i].type != other.params[i].type) return false;
            if (params[i].mode != other.params[i].mode) return false;
        }
        return true;
    }

    // Имена параметров совпадают
    bool SameParamNames(const FunctionInfo& other) const {
        if (params.size() != other.params.size()) return false;
        for (int i = 0; i < params.size(); i++) {
            if (params[i].name != other.params[i].name) return false;
        }
        return true;
    }

    // Находит локальную переменную по имени
    LocalInfo* FindLocal(const std::string& localName) {
        for (int i = 0; i < locals.size(); i++) {
            if (locals[i].name == localName) return &locals[i];
        }
        return nullptr;
    }
};

// Информация о классе
struct ClassInfo {
    std::string name;
    std::string parentName;   // родитель
    int line = 0;       // положение объявления (для ошибок)
    int column = 0;
    ClassInfo* parent = nullptr;    // ссылка на родителя
    bool isMembersDeclared = false; // поля и методы класса уже разобраны
    bool isDefined = false;   // false для forward объявлений
    std::vector<VariableInfo> fields; // поля объявленные в классе
    bool isAbstract = false;                // есть хотя бы один абстрактный метод
    std::vector<FunctionInfo> methods;      // методы объявленные в классе

    // Находит поле по имени среди объявленных в классе
    VariableInfo* FindOwnField(const std::string& fieldName) {
        for (int i = 0; i < fields.size(); i++) {
            if (fields[i].name == fieldName) return &fields[i];
        }
        return nullptr;
    }

    // Находит метод по имени среди объявленных в классе
    FunctionInfo* FindOwnMethod(const std::string& methodName) {
        for (int i = 0; i < methods.size(); i++) {
            if (methods[i].name == methodName) return &methods[i];
        }
        return nullptr;
    }

    // Находит поле по имени в классе или среди его предков
    VariableInfo* FindField(const std::string& fieldName) {
        for (ClassInfo* current = this; current != nullptr; current = current->parent) {
            VariableInfo* found = current->FindOwnField(fieldName);
            if (found != nullptr) {
                return found;
            }
        }
        return nullptr;
    }

    // Находит метод по имени в классе или среди его предков
    FunctionInfo* FindMethod(const std::string& methodName) {
        for (ClassInfo* current = this; current != nullptr; current = current->parent) {
            FunctionInfo* found = current->FindOwnMethod(methodName);
            if (found != nullptr) {
                return found;
            }
        }
        return nullptr;
    }
};

class SemanticTables {
public:
    inline static std::map<std::string, ClassInfo> classes;
    inline static std::map<std::string, DataType> types; // Все известные имена типов
    inline static std::map<std::string, ConstInfo> constants; // Именованные константы и элементы перечислений
    inline static std::map<std::string, VariableInfo> globals; // Глобальные переменные
    inline static std::map<std::string, FunctionInfo> functions; // Глобальные  подпрограммы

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
