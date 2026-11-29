#include "SemanticAnalyzer.h"
#include "core/Console.h"

// Выполняет семантический анализ
void SemanticAnalyzer::Analyze(ProgramNode* root) {
    TransformTree(root);
    if (Console::HasErrors()) return;

    // ...
}

void SemanticAnalyzer::TransformTree(ProgramNode* root) {}
