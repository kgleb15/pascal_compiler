#ifndef PASCAL_COMPILER_DATATYPE_H
#define PASCAL_COMPILER_DATATYPE_H
#include <string>
#include <vector>


enum DataTypeKind {
    ENUM_DT_UNKNOWN,
    ENUM_DT_VOID,
    ENUM_DT_INTEGER,
    ENUM_DT_REAL,
    ENUM_DT_BOOLEAN,
    ENUM_DT_CHAR,
    ENUM_DT_STRING,
    ENUM_DT_ENUM,
    ENUM_DT_CLASS,
    ENUM_DT_NIL,
};

struct ArrayRange {
    bool isDynamic = false;
    int low = 0;
    int high = -1;
};

// Тип значения выражения/переменной
class DataType {
public:
    DataTypeKind kind = ENUM_DT_UNKNOWN;
    std::string name;   // Имя перечисления, классса
    int dimension = 0;  // Число измерений массива

    std::vector<ArrayRange> ranges; // Границы по измерениям

    DataType() {}
    DataType(DataTypeKind kind, const std::string& name = "", int dimension = 0) {
        this->kind = kind;
        this->name = name;
        this->dimension = dimension;
    }

    static DataType Integer() { return DataType(ENUM_DT_INTEGER); }
    static DataType Real() { return DataType(ENUM_DT_REAL); }
    static DataType Boolean() { return DataType(ENUM_DT_BOOLEAN); }
    static DataType Char() { return DataType(ENUM_DT_CHAR); }
    static DataType String() { return DataType(ENUM_DT_STRING); }
    static DataType Void() { return DataType(ENUM_DT_VOID); }
    static DataType Nil() { return DataType(ENUM_DT_NIL); }
    static DataType Enum(const std::string& name)  { return DataType(ENUM_DT_ENUM, name); }
    static DataType Class(const std::string& name) { return DataType(ENUM_DT_CLASS, name); }


    bool operator==(const DataType& other) const {
        return kind == other.kind && name == other.name && dimension == other.dimension;
    }

    bool operator!=(const DataType& other) const {
        return kind != other.kind || name != other.name || dimension != other.dimension;
    }


    bool IsArray() const {
        return dimension > 0;
    }

    bool IsUnknown() const {
        return kind == ENUM_DT_UNKNOWN;
    }

    bool IsNumeric() const {
        return !IsArray() && (kind == ENUM_DT_INTEGER || kind == ENUM_DT_REAL);
    }

    bool IsOrdinal() const {
        return !IsArray() && (kind == ENUM_DT_INTEGER || kind == ENUM_DT_CHAR || kind == ENUM_DT_BOOLEAN || kind == ENUM_DT_ENUM);
    }
};

#endif //PASCAL_COMPILER_DATATYPE_H
