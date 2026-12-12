#include "SemanticAnalyzer.h"
#include "core/Console.h"
#include "ast/ProgramNode.h"
#include "ast/BlockNode.h"
#include "ast/DeclNode.h"
#include "ast/SubroutineNode.h"
#include "ast/StmtNode.h"
#include "ast/ExprNode.h"
#include "semantic/SemanticTables.h"
#include "ast/TypeNode.h"
#include "semantic/ConstEvaluator.h"


// Выполняет семантический анализ
void SemanticAnalyzer::Analyze(ProgramNode* root) {
    SemanticTables::RegisterBuiltinTypes();

    TransformTree(root);
    if (Console::HasErrors()) return;

    RegisterClassNames(root);
    if (Console::HasErrors()) return;

    DeclareGlobals(root);
    if (Console::HasErrors()) return;
    // ...
}

void SemanticAnalyzer::TransformTree(ProgramNode* root) {
    TransformBlock(root->block);
}

void SemanticAnalyzer::TransformBlock(BlockNode* block) {
    if (!block) return;
    TransformDecl(block->declarations);
    TransformStmt(block->body);
}

void SemanticAnalyzer::TransformDecl(DeclNode* decl) {
    if (!decl) return;
    for (int i =0; i < decl->items.size(); i++) { // Ищем тела подпрограмм
        TransformDecl(decl->items[i]);
    }

    if (decl->subroutine) {
        TransformBlock(decl->subroutine->body);
    }
}

void SemanticAnalyzer::TransformStmt(StmtNode* stmt) {
    if (!stmt) return;
    // В начале обрабатываем потомков
    // Выражения
    TransformExpr(stmt->target);
    TransformExpr(stmt->value);
    TransformExpr(stmt->callExpr);
    TransformExpr(stmt->startExpr);
    TransformExpr(stmt->endExpr);
    TransformExpr(stmt->collection);
    TransformExpr(stmt->condition);

    // Stmt
    for (int i =0; i< stmt->stmtList.size(); i++) {
        TransformStmt(stmt->stmtList[i]);
    }
    TransformStmt(stmt->loopBody);
    TransformStmt(stmt->thenBranch);
    TransformStmt(stmt->elseBranch);

    // Обработка составного присваивания
    ExprNodeType opType;
    switch (stmt->nodeType) {
        case ENUM_STMT_ADD_ASSIGN: opType = ENUM_EXPR_ADD; break;
        case ENUM_STMT_SUB_ASSIGN: opType = ENUM_EXPR_SUB; break;
        case ENUM_STMT_MUL_ASSIGN: opType = ENUM_EXPR_MUL; break;
        case ENUM_STMT_DIV_ASSIGN: opType = ENUM_EXPR_DIVIDE; break;
        default: return;
    }
    // Создаем новый узел  в зависимости от типа
    stmt->value = ExprNode::CreateBinaryNode(opType, stmt->target->Clone(), stmt->value);

    stmt->nodeType = ENUM_STMT_ASSIGN; // Делаем обычным присваиванием
}

void SemanticAnalyzer::TransformExpr(ExprNode* expr) {
    if (!expr) return;
    TransformExpr(expr->leftOperand);
    TransformExpr(expr->rightOperand);
    TransformExpr(expr->operand);
    TransformExpr(expr->object);
    TransformExpr(expr->arrayBase);
    for (int i=0; i<expr->arguments.size(); i++) {
        TransformExpr(expr->arguments[i]);
    }
    for (int i=0; i<expr->list_elements.size(); i++) {
        TransformExpr(expr->list_elements[i]);
    }

    // Преобразование индексов массива, которые изначально в плоском виде
    if (expr->nodeType == ENUM_EXPR_INDEX && expr->arguments.size() > 1) {
        ExprNode* base = expr->arrayBase;
        for (int i = 0; i + 1 < expr->arguments.size(); i++) {
            base = ExprNode::CreateIndexNode(base, {expr->arguments[i]}); // оборачиваем базу в новый INDEX
        }
        expr->arrayBase = base; // Итоговая база текущего узла
        expr->arguments = {expr->arguments[expr->arguments.size() - 1]}; // Оставляем только последний индекс
    }
}


// Проходим по секциям type и запоминаем классы
void SemanticAnalyzer::RegisterClassNames(ProgramNode* root) {
    DeclNode* decls = root->block->declarations;
    if (!decls) return;

    for (int i=0; i < decls->items.size(); i++) {
        DeclNode* section = decls->items[i];
        if (section->nodeType == ENUM_DECL_TYPE_SECTION) {
            for (int j = 0; j < section->items.size(); j++) {
                RegisterClassName(section->items[j]);
            }
        }
    }

    // класс объявили через forward, а потом не определили

    for (auto it = SemanticTables::classes.begin(); it != SemanticTables::classes.end(); ++it) {
        if (!it->second.isDefined) {
            Console::Error(0, "Класс '" + it->first + "' объявлен, но не определен");
        }
    }
}

void SemanticAnalyzer::RegisterClassName(DeclNode* typeDecl) {
    TypeNode* type = typeDecl->declType;
    if (type->nodeType != ENUM_TYPE_CLASS && type->nodeType != ENUM_TYPE_CLASS_FORWARD) {
        return; // TODO:
    }

    bool isForward = (type->nodeType == ENUM_TYPE_CLASS_FORWARD);

    auto found = SemanticTables::classes.find(typeDecl->name);
    if (found == SemanticTables::classes.end()) { // имя встретилось впервые
        ClassInfo info;
        info.name = typeDecl->name;
        info.parentName = type->parentName;
        info.isDefined = !isForward;
        SemanticTables::classes[typeDecl->name] = info;
        SemanticTables::types[typeDecl->name] = DataType::Class(typeDecl->name);
        return;
    }

    // Имя уже есть допустимо только для forward
    if (!found->second.isDefined && !isForward) {
        found->second.parentName = type->parentName;
        found->second.isDefined = true;
        return;
    }

    Console::Error(0, "Класс '" + typeDecl->name + "' объявлен повторно");
}

// Проход по объявлениям верхнего уровня
void SemanticAnalyzer::DeclareGlobals(ProgramNode* root) {
    DeclNode* decls = root->block->declarations;
    if (!decls) return;

    for (int i = 0; i < decls->items.size(); i++) {
        DeclNode* section = decls->items[i];
        if (section->nodeType == ENUM_DECL_CONST_SECTION) {
            for (int j = 0; j < section->items.size(); j++) {
                DeclareConstant(section->items[j]);
            }
        }
        if (section->nodeType == ENUM_DECL_TYPE_SECTION) {
            for (int j = 0; j < section->items.size(); j++) {
                DeclareType(section->items[j]);
            }
        }
        if (section->nodeType == ENUM_DECL_VAR_SECTION) {
            for (int j = 0; j < section->items.size(); j++) {
                DeclareVariable(section->items[j]);
            }
        }
        // TODO
    }
}

void SemanticAnalyzer::DeclareConstant(DeclNode* constDecl) {
    if (SemanticTables::constants.count(constDecl->name) > 0) {
        Console::Error(0, "Константа '" + constDecl->name + "' объявлена повторно");
        return;
    }

    ConstInfo value;
    if (!ConstEvaluator::Evaluate(constDecl->initValue, value)) return; // Вычисляем значение константы

    // Если тип указан явно
    TypeNode* declType = constDecl->declType;
    if (declType != nullptr && (declType->nodeType == ENUM_TYPE_NAME || declType->nodeType == ENUM_TYPE_STRING)) {
        DataType declared;
        if (declType->nodeType == ENUM_TYPE_STRING) {
            declared = DataType::String();
        } else {
            auto found = SemanticTables::types.find(declType->name);
            if (found == SemanticTables::types.end()) {
                Console::Error(0, "Неизвестный тип '" + declType->name + "'");
                return;
            }
            declared = found->second;
        }

        if (declared.kind == ENUM_DT_REAL && value.type.kind == ENUM_DT_INTEGER) {
            value.type = DataType::Real(); // целое становится вещественным
            value.realValue = (double)value.intValue;
        } else if (declared.kind == ENUM_DT_STRING && value.type.kind == ENUM_DT_CHAR) {
            value.type = DataType::String(); // присваиваемый char считаем строкой
        } else if (declared != value.type) {
            Console::Error(0, "Тип значения не подходит к типу константы '" + constDecl->name + "'");
            return;
        }
    }
    // TODO: типизированные константы других видов

    SemanticTables::constants[constDecl->name] = value;
}

void SemanticAnalyzer::DeclareType(DeclNode* typeDecl) {
    TypeNode* type = typeDecl->declType;

    // Классы
    if (type->nodeType == ENUM_TYPE_CLASS || type->nodeType == ENUM_TYPE_CLASS_FORWARD) {
        return; // классы уже зарегистрированы
    }

    // Для всех остальных видов типов имя должно быть свободно
    if (SemanticTables::types.count(typeDecl->name) > 0) {
        Console::Error(0, "Тип '" + typeDecl->name + "' объявлен повторно");
        return;
    }

    if (type->nodeType == ENUM_TYPE_ENUM) {
        DeclareEnum(typeDecl->name, type);
        return;
    }

    // Псевдоним или диапазон или массив
    if (SemanticTables::types.count(typeDecl->name) > 0) {
        Console::Error(0, "Тип '" + typeDecl->name + "' объявлен повторно");
        return;
    }
    DataType resolved;
    if (!ResolveType(type, resolved)) return;
    SemanticTables::types[typeDecl->name] = resolved;
}

void SemanticAnalyzer::DeclareEnum(const std::string& enumName, TypeNode* enumType) {
    SemanticTables::types[enumName] = DataType::Enum(enumName);

    int nextValue = 0; // номер, который получит следующий элемент
    for (int i = 0; i < enumType->enumElements.size(); i++) {
        TypeNode* element = enumType->enumElements[i];

        if (element->enumElementNumber != nullptr) { // явно заданный номер
            ConstInfo number;
            if (!ConstEvaluator::Evaluate(element->enumElementNumber, number)) return;
            if (number.type.kind != ENUM_DT_INTEGER) {
                Console::Error(0, "Номер элемента '" + element->name + "' должен быть целым числом");
                return;
            }
            nextValue = number.intValue;
        }

        if (SemanticTables::constants.count(element->name) > 0) {
            Console::Error(0, "Идентификатор '" + element->name + "' уже объявлен");
            return;
        }
        ConstInfo value;
        value.type = DataType::Enum(enumName);
        value.enumValue = nextValue;
        SemanticTables::constants[element->name] = value;
        nextValue++;
    }
}

// Определяет тип по узлу дерева
bool SemanticAnalyzer::ResolveType(TypeNode* type, DataType& result) {
    switch (type->nodeType) {
        case ENUM_TYPE_NAME: { // integer, название класса, ранее объявленный псевдоним...
            auto found = SemanticTables::types.find(type->name);
            if (found == SemanticTables::types.end()) {
                Console::Error(0, "Неизвестный тип " + type->name);
                return false;
            }
            result = found->second;
            return true;
        }
        case ENUM_TYPE_STRING:
            result = DataType::String();
            return true;
        case ENUM_TYPE_RANGE: {
            long long low; long long high;
            return ResolveRange(type, result, low, high);
        }
        case ENUM_TYPE_ARRAY:
            return ResolveArray(type, result);
        default:
            Console::Error(0, "тип не поддерживается");
            return false;
    }
}

bool SemanticAnalyzer::ResolveRange(TypeNode* type, DataType& indexType, long long& low, long long& high) {
    ConstInfo lowValue;
    ConstInfo highValue;
    if (!ConstEvaluator::Evaluate(type->rangeLow, lowValue)) return false;
    if (!ConstEvaluator::Evaluate(type->rangeHigh, highValue)) return false;

    if (!lowValue.type.IsOrdinal() || lowValue.type != highValue.type) {
        Console::Error(0, "Границы диапазона должны быть порядковыми значениями одного типа");
        return false;
    }
    if (lowValue.GetOrdinal() > highValue.GetOrdinal()) {
        Console::Error(0, "Нижняя граница диапазона больше верхней");
        return false;
    }

    indexType = lowValue.type; // тип диапазона это тип его границ
    low = lowValue.GetOrdinal(); // отдаем нижнюю границу как число
    high = highValue.GetOrdinal(); // отдаем верхнюю границу как число
    return true;
}

bool SemanticAnalyzer::ResolveArray(TypeNode* type, DataType& result) {
    DataType element; // Тип элементов (может быть и вложенный массив)
    if (!ResolveType(type->arrayElementType, element)) return false; // определяем тип элементов

    std::vector<ArrayRange> ranges; // Измерения массива
    for (int i = 0; i < type->arrayRanges.size(); i++) {
        DataType indexType; // тип индекса этого измерения
        long long low;
        long long high;
        if (!ResolveRange(type->arrayRanges[i], indexType, low, high)) return false; // вычисляем диапазон

        ArrayRange range;
        range.low = low;
        range.high = high;
        range.indexKind = indexType.kind;
        range.indexName = indexType.name;
        ranges.push_back(range);
    }

    // Итоговый тип
    result = element;   // kind и name берем у элемента
    result.dimension = element.dimension + ranges.size();
    // дописываем в конец наших измерений измерения элемента
    ranges.insert(ranges.end(), element.ranges.begin(), element.ranges.end());
    result.ranges = ranges;
    return true;
}

void SemanticAnalyzer::DeclareVariable(DeclNode* varDecl) {
    DataType type;
    if (!ResolveType(varDecl->declType, type)) return;

    // Перебираем все имена в объявлении (через запятую)
    for (int i = 0; i < varDecl->varNames.size(); i++) {
        const std::string& name = varDecl->varNames[i];

        // Имя не должно ни с чем совпадать
        if (SemanticTables::globals.count(name) > 0 || SemanticTables::constants.count(name) > 0) {
            Console::Error(0, "Идентификатор " + name + " уже объявлен");
            return;
        }
        // Добавляем новое имя в список всех var
        VariableInfo info;
        info.name = name;
        info.type = type;
        SemanticTables::globals[name] = info;
    }
}
