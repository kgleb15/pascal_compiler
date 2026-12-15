#ifndef PASCAL_COMPILER_PARAMNODE_H
#define PASCAL_COMPILER_PARAMNODE_H
#include <string>
#include <vector>

#include "ExprNode.h"
#include "TypeNode.h"
#include "parser.hpp"


enum ParamNodeType {
    ENUM_PARAM_VALUE,
    ENUM_PARAM_VAR,
    ENUM_PARAM_CONST,
    ENUM_PARAM_LIST, // общий список параметров функции/процедуры
};

class DeclNode;

class ParamNode {
    friend class DotPrinter;
    friend class SemanticAnalyzer;
protected:
    int id;
    ParamNodeType nodeType;

    std::vector<std::string> names;   // имена параметров одной группы (у одиночного один элемент)
    TypeNode* paramType = nullptr;
    ExprNode* defaultValue = nullptr;  // Значение по умолчанию
    std::vector<ParamNode*> paramList; // Список групп параметров

    ParamNode() {
        id = NextNodeId();
    }

public:
    YYLTYPE loc;   // положение узла в исходном тексте
    static ParamNode* CreateParamGroup(ParamNodeType nodeType, DeclNode* idList, TypeNode* type, ExprNode* defaultValue);
    static ParamNode* CreateParam(ParamNodeType nodeType, const std::string& name, TypeNode* type, ExprNode* defaultValue);

    static ParamNode* CreateParamList(ParamNode* first);
    static ParamNode* CreateEmptyParamList();
    static ParamNode* AddToParamList(ParamNode* list, ParamNode* param);

    std::vector<ParamNode*>& getParamList() {
        return paramList;
    }
};

#endif //PASCAL_COMPILER_PARAMNODE_H
