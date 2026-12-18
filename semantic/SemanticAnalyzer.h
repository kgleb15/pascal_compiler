#ifndef PASCAL_COMPILER_SEMANTICANALYZER_H
#define PASCAL_COMPILER_SEMANTICANALYZER_H
#include <string>
#include "DataType.h"
#include "SemanticTables.h"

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

    // Четвертый проход: тела подпрограмм и методов
    static void AnalyzeBodies(ProgramNode* root);
    static void AnalyzeSubroutine(SubroutineNode* sub);
    static FunctionInfo* FindFunctionInfo(SubroutineNode* sub, ClassInfo*& owner);
    static bool AddLocal(const std::string& name, const DataType& type, PassMode mode, bool isParam, int line, int column);
    static void DeclareLocals(DeclNode* decls);
    static void DeclareLocalVariable(DeclNode* varDecl);

    static void PrintLocals(SubroutineNode* sub, FunctionInfo& info, ClassInfo* owner);

    // Контекст: что разбираем сейчас
    inline static ClassInfo* currentClass = nullptr;        // класс (null вне метода)
    inline static FunctionInfo* currentFunction = nullptr;  // подпрограмма (null в главном блоке)

    

    // Определение типа по узлу дерева
    static bool ResolveType(TypeNode* type, DataType& result);
    static bool ResolveRange(TypeNode* type, DataType& indexType, long long& low, long long& high);
    static bool ResolveArray(TypeNode* type, DataType& result);
};


#endif //PASCAL_COMPILER_SEMANTICANALYZER_H
