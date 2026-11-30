#ifndef PASCAL_COMPILER_SEMANTICANALYZER_H
#define PASCAL_COMPILER_SEMANTICANALYZER_H

class ProgramNode;
class BlockNode;
class DeclNode;
class StmtNode;
class ExprNode;

class SemanticAnalyzer {
public:
    static void Analyze(ProgramNode* root);

private:
    static void TransformTree(ProgramNode* root);   // Первый проход: преобразования, не требующие знания типов

    // Преобразования первого прохода
    static void TransformBlock(BlockNode* block);
    static void TransformDecl(DeclNode* decl);
    static void TransformStmt(StmtNode* stmt);
    static void TransformExpr(ExprNode* expr);

};


#endif //PASCAL_COMPILER_SEMANTICANALYZER_H
