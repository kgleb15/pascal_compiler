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
        case ENUM_EXPR_DIVIDE:
        case ENUM_EXPR_DIV:
        case ENUM_EXPR_MOD:
            return EvaluateBinary(expr, result);
        case ENUM_EXPR_UNARY_MINUS:
        case ENUM_EXPR_UNARY_PLUS:
            return EvaluateUnary(expr, result);
        case ENUM_EXPR_STRING:
            if (expr->stringValue.size() == 1) { // TODO: пока считаем как char
                result.type = DataType::Char();
                result.charValue = expr->stringValue[0]; // TODO расширить charValue
            } else {
                result.type = DataType::String();
                result.stringValue = expr->stringValue;
            }
            return true;
        case ENUM_EXPR_MEMBER:
            return EvaluateEnumElement(expr, result);
        default:
            Console::Error(expr->loc.first_line, expr->loc.first_column, "Выражение не константа");
            return false;
    }
}

// Берем значение ранее объявленной константы
bool ConstEvaluator::EvaluateId(ExprNode* expr, ConstInfo& result) {
    auto found = SemanticTables::constants.find(expr->name);
    if (found == SemanticTables::constants.end()) {
        Console::Error(expr->loc.first_line, expr->loc.first_column, "'" + expr->name + "' не является константой");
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
        Console::Error(expr->loc.first_line, expr->loc.first_column, "Арифметическая операция не с числом");
        return false;
    }

    // Вещественное деление "/"
    if (expr->nodeType == ENUM_EXPR_DIVIDE) {
        // TODO: подумать над делением на ноль
        result.type = DataType::Real();
        result.realValue = AsReal(left) / AsReal(right);
        return true;
    }

    // div, mod
    if (expr->nodeType == ENUM_EXPR_DIV || expr->nodeType == ENUM_EXPR_MOD) {
        if (left.type.kind != ENUM_DT_INTEGER || right.type.kind != ENUM_DT_INTEGER) {
            Console::Error(expr->loc.first_line, expr->loc.first_column, "div и mod применимы только к целым числам");
            return false;
        }
        // TODO: подумать над делением на ноль

        result.type = DataType::Integer();
        if (expr->nodeType == ENUM_EXPR_DIV) result.intValue = left.intValue / right.intValue;
        else if (expr->nodeType == ENUM_EXPR_MOD) result.intValue = left.intValue % right.intValue;
        return true;
    }

    // Оба операнда целые числа
    if (left.type.kind == ENUM_DT_INTEGER && right.type.kind == ENUM_DT_INTEGER) {
        result.type = DataType::Integer();
        if (expr->nodeType == ENUM_EXPR_ADD) result.intValue = left.intValue + right.intValue;
        else if (expr->nodeType == ENUM_EXPR_SUB) result.intValue = left.intValue - right.intValue;
        else if (expr->nodeType == ENUM_EXPR_MUL) result.intValue = left.intValue * right.intValue;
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

// Унарные + -
bool ConstEvaluator::EvaluateUnary(ExprNode* expr, ConstInfo& result) {
    ConstInfo operand;
    if (!Evaluate(expr->operand, operand)) return false;

    if (!operand.type.IsNumeric()) {
        Console::Error(expr->loc.first_line, expr->loc.first_column, "Унарные + и - применимы только к числам");
        return false;
    }

    result = operand;
    if (expr->nodeType == ENUM_EXPR_UNARY_MINUS) {
        if (operand.type.kind == ENUM_DT_INTEGER) {
            result.intValue = -operand.intValue;
        } else {
            result.realValue = -operand.realValue;
        }
    }
    return true;
}

// Элементы перечисления с указанием типа
bool ConstEvaluator::EvaluateEnumElement(ExprNode* expr, ConstInfo& result) {
    if (expr->object->nodeType != ENUM_EXPR_ID) {
        Console::Error(expr->loc.first_line, expr->loc.first_column, "Неккоректная запись member"); // TODO сообщение об ошибке
        return false;
    }
    std::string enumName = expr->object->name; // Сохраняем название типа

    // Элемент должен существовать и принадлежать именно этому перечислению
    auto found = SemanticTables::constants.find(expr->name);
    if (found == SemanticTables::constants.end() || found->second.type != DataType::Enum(enumName)) {
        Console::Error(expr->loc.first_line, expr->loc.first_column, "'" + enumName + "' не содержит элемента '" + expr->name + "'");
        return false;
    }
    result = found->second;
    return true;
}

