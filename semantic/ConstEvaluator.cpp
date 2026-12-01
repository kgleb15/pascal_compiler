#include "ConstEvaluator.h"
#include "ast/ExprNode.h"
#include "core/Console.h"

bool ConstEvaluator::Evaluate(ExprNode* expr, ConstInfo& result) {
    switch (expr->nodeType) {
        case ENUM_EXPR_INT:
            result.type = DataType::Integer();
            result.intValue = expr->intValue;
            return true;
        case ENUM_EXPR_REAL:
            result.type = DataType::Real();
            result.realValue = expr->realValue;
            return true;
        case ENUM_EXPR_ID:
            return EvaluateId(expr, result);
        case ENUM_EXPR_ADD:
        case ENUM_EXPR_SUB:
        case ENUM_EXPR_MUL:
            return EvaluateBinary(expr, result);
        default:
            Console::Error(0, "Выражение не константа"); // TODO:
            return false;
    }
}

// Берем значение ранее объявленной константы
bool ConstEvaluator::EvaluateId(ExprNode* expr, ConstInfo& result) {
    auto found = SemanticTables::constants.find(expr->name);
    if (found == SemanticTables::constants.end()) {
        Console::Error(0, "'" + expr->name + "' не является  ранее объявленной константой");
        return false;
    }
    result = found->second;
    return true;
}

bool ConstEvaluator::EvaluateBinary(ExprNode* expr, ConstInfo& result) {
    ConstInfo left, right;
    if (!Evaluate(expr->leftOperand, left)) return false;
    if (!Evaluate(expr->rightOperand, right)) return false;

    // Один из операндов не число
    if (!left.type.IsNumeric() || !right.type.IsNumeric()) {
        Console::Error(0, "Арифметическая операция не с числом");
        return false;
    }

    // Оба операнда целые числа
    if (left.type.kind == ENUM_DT_INTEGER && right.type.kind == ENUM_DT_INTEGER) {
        result.type = DataType::Integer();
        if (expr->nodeType == ENUM_EXPR_ADD) result.intValue = left.intValue + right.intValue;
        if (expr->nodeType == ENUM_EXPR_SUB) result.intValue = left.intValue - right.intValue;
        if (expr->nodeType == ENUM_EXPR_MUL) result.intValue = left.intValue * right.intValue;
        return true;
    }

    // Если хотя бы один из операндов - вещественный
    double a = AsReal(left);
    double b = AsReal(right);
    result.type = DataType::Real();
    if (expr->nodeType == ENUM_EXPR_ADD) result.realValue = a + b;
    if (expr->nodeType == ENUM_EXPR_SUB) result.realValue = a - b;
    if (expr->nodeType == ENUM_EXPR_MUL) result.realValue = a * b;

    return true;
}

double ConstEvaluator::AsReal(const ConstInfo& value) {
    return value.type.kind == ENUM_DT_REAL ? value.realValue : (double)value.intValue;
}
