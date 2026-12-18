#ifndef PASCAL_COMPILER_SEMANTICANALYZER_H
#define PASCAL_COMPILER_SEMANTICANALYZER_H
#include <string>
#include "DataType.h"

struct ClassInfo;
class SubroutineNode;
struct FunctionInfo;
class TypeNode;
class ProgramNode;
class BlockNode;
class DeclNode;
class StmtNode;
class ExprNode;

class SemanticAnalyzer {
public:
    static void Analyze(ProgramNode* root);

private:
    // Первый проход: преобразования, не требующие знания типов
    static void TransformTree(ProgramNode* root);
    static void TransformBlock(BlockNode* block);
    static void TransformDecl(DeclNode* decl);
    static void TransformStmt(StmtNode* stmt);
    static void TransformExpr(ExprNode* expr);

    // Второй проход: имена классов
    static void RegisterClassNames(ProgramNode* root);
    static void RegisterClassName(DeclNode* typeDecl);

    // Третий проход: объявления верхнего уровня
    static void DeclareGlobals(ProgramNode* root);
    static void DeclareConstant(DeclNode* constDecl);
    static void DeclareType(DeclNode* typeDecl);
    static void DeclareEnum(const std::string& enumName, TypeNode* enumType);
    static void DeclareVariable(DeclNode* varDecl);
    static void DeclareSubroutine(DeclNode* subDecl);
    static bool ReadParams(SubroutineNode* sub, FunctionInfo& info);
    static void DeclareClassMembers(const std::string& className, TypeNode* classType);
    static void LinkParent(ClassInfo& classInfo);
    static void DeclareGeneratedConstructors(ClassInfo& classInfo);
    static void DeclareField(ClassInfo& classInfo, const std::vector<std::string>& names, TypeNode* typeNode);
    static void DeclareMethod(ClassInfo& classInfo, SubroutineNode* sub);
    static bool ReadMethodModifiers(SubroutineNode* sub, FunctionInfo& method);
    static bool ReadSignature(SubroutineNode* sub, FunctionInfo& info);
    static void BindMethodBody(SubroutineNode* sub);
    static void CheckMethodsImplemented();



    // Определение типа по узлу дерева
    static bool ResolveType(TypeNode* type, DataType& result);
    static bool ResolveRange(TypeNode* type, DataType& indexType, long long& low, long long& high);
    static bool ResolveArray(TypeNode* type, DataType& result);
};


#endif //PASCAL_COMPILER_SEMANTICANALYZER_H
