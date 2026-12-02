#ifndef PASCAL_COMPILER_CONSTEVALUATOR_H
#define PASCAL_COMPILER_CONSTEVALUATOR_H
#include "SemanticTables.h"

class ExprNode;

// Вычисляет значение константного выражения в дереве
class ConstEvaluator {
public:
    static bool Evaluate(ExprNode* expr, ConstInfo& result);
private:
    static bool EvaluateId(ExprNode* expr, ConstInfo& result);
    static bool EvaluateBinary(ExprNode* expr, ConstInfo& result);
    static bool EvaluateUnary(ExprNode* expr, ConstInfo& result);
    static double AsReal(const ConstInfo& value);
    static bool EvaluateEnumElement(ExprNode* expr, ConstInfo& result);
};


#endif //PASCAL_COMPILER_CONSTEVALUATOR_H
