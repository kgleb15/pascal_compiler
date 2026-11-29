#ifndef PASCAL_COMPILER_SEMANTICANALYZER_H
#define PASCAL_COMPILER_SEMANTICANALYZER_H

class ProgramNode;

class SemanticAnalyzer {
public:
    static void Analyze(ProgramNode* root);

private:
    static void TransformTree(ProgramNode* root);   // Первый проход: преобразования, не требующие знания типов
    // static void CollectTypes(ProgramNode* root);

};


#endif //PASCAL_COMPILER_SEMANTICANALYZER_H
