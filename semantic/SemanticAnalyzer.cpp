#include "SemanticAnalyzer.h"

#include <iostream>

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
    SemanticTables::RegisterBuiltinConstants();

    TransformTree(root);
    if (Console::HasErrors()) return;

    RegisterClassNames(root);
    if (Console::HasErrors()) return;

    DeclareGlobals(root);
    if (Console::HasErrors()) return;

    AnalyzeBodies(root);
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
    stmt->value->loc = stmt->loc;

    stmt->nodeType = ENUM_STMT_ASSIGN; // Делаем текущ. узел обычным присваиванием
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
            base->loc = expr->loc;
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
            Console::Error(it->second.line, it->second.column, "Класс '" + it->first + "' объявлен, но не определен");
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
        info.line = typeDecl->loc.first_line;
        info.column = typeDecl->loc.first_column;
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
        found->second.line = typeDecl->loc.first_line;
        found->second.column = typeDecl->loc.first_column;
        return;
    }

    Console::Error(typeDecl->loc.first_line, typeDecl->loc.first_column, "Класс '" + typeDecl->name + "' объявлен повторно");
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
        if (section->nodeType == ENUM_DECL_SUBROUTINE) {
            DeclareSubroutine(section);
        }
    }

    // Проверяем, что все методы реализованы
    CheckMethodsImplemented();

    // проходимся по forward объявлениям без определений
    for (auto it = SemanticTables::functions.begin(); it != SemanticTables::functions.end(); ++it) {
        if (!it->second.hasBody) {
            Console::Error(it->second.line, it->second.column, "Подпрограмма " + it->first + " объявлена как forward, но не определена");
        }
    }
}

void SemanticAnalyzer::DeclareConstant(DeclNode* constDecl) {
    if (SemanticTables::constants.count(constDecl->name) > 0) {
        Console::Error(constDecl->loc.first_line, constDecl->loc.first_column, "Константа '" + constDecl->name + "' объявлена повторно");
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
                Console::Error(declType->loc.first_line, declType->loc.first_column, "Неизвестный тип '" + declType->name + "'");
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
            Console::Error(constDecl->loc.first_line, constDecl->loc.first_column, "Тип значения не подходит к типу константы");
            return;
        }
    }
    // TODO: типизированные константы других видов

    SemanticTables::constants[constDecl->name] = value;
}

void SemanticAnalyzer::DeclareType(DeclNode* typeDecl) {
    TypeNode* type = typeDecl->declType;

    // Классы
    if (type->nodeType == ENUM_TYPE_CLASS_FORWARD) {
        return; // имя уже зарегистрировано на предыдущем проходем (полей нет)
    }
    if (type->nodeType == ENUM_TYPE_CLASS) {
        DeclareClassMembers(typeDecl->name, type);
        return;
    }

    // Для всех остальных видов типов имя должно быть свободно
    if (SemanticTables::types.count(typeDecl->name) > 0) {
        Console::Error(typeDecl->loc.first_line, typeDecl->loc.first_column, "Тип '" + typeDecl->name + "' объявлен повторно");
        return;
    }

    if (type->nodeType == ENUM_TYPE_ENUM) {
        DeclareEnum(typeDecl->name, type);
        return;
    }

    // Псевдоним или диапазон или массив
    if (SemanticTables::types.count(typeDecl->name) > 0) {
        Console::Error(typeDecl->loc.first_line, typeDecl->loc.first_column, "Тип '" + typeDecl->name + "' объявлен повторно");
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
                Console::Error(element->loc.first_line, element->loc.first_column, "Номер элемента '" + element->name + "' должен быть целым числом");
                return;
            }
            nextValue = number.intValue;
        }

        if (SemanticTables::constants.count(element->name) > 0) {
            Console::Error(element->loc.first_line, element->loc.first_column, "Идентификатор '" + element->name + "' уже объявлен");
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
                Console::Error(type->loc.first_line, type->loc.first_column, "Неизвестный тип '" + type->name + "'");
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
            Console::Error(type->loc.first_line, type->loc.first_column, "тип не поддерживается");
            return false;
    }
}

bool SemanticAnalyzer::ResolveRange(TypeNode* type, DataType& indexType, long long& low, long long& high) {
    ConstInfo lowValue;
    ConstInfo highValue;
    if (!ConstEvaluator::Evaluate(type->rangeLow, lowValue)) return false;
    if (!ConstEvaluator::Evaluate(type->rangeHigh, highValue)) return false;

    if (!lowValue.type.IsOrdinal() || lowValue.type != highValue.type) {
        Console::Error(type->loc.first_line, type->loc.first_column, "Границы диапазона должны быть порядковыми значениями одного типа");
        return false;
    }
    if (lowValue.GetOrdinal() > highValue.GetOrdinal()) {
        Console::Error(type->loc.first_line, type->loc.first_column, "Нижняя граница диапазона больше верхней");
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
            Console::Error(varDecl->loc.first_line, varDecl->loc.first_column, "Идентификатор '" + name + "' уже объявлен");
            return;
        }
        // Добавляем новое имя в список всех var
        VariableInfo info;
        info.name = name;
        info.type = type;
        SemanticTables::globals[name] = info;
    }
}

void SemanticAnalyzer::DeclareSubroutine(DeclNode* subDecl) {
    SubroutineNode* sub = subDecl->subroutine;

    if (sub->nameParts.size() > 1) { // реализация метода
        BindMethodBody(sub);
        return;
    }

    // Проверяем, что это не конструктор или деструктор
    if (sub->nodeType == ENUM_SUB_CONSTRUCTOR || sub->nodeType == ENUM_SUB_DESTRUCTOR) {
        Console::Error(subDecl->loc.first_line, subDecl->loc.first_column, "Конструктор и деструктор бывают только у класса");
        return;
    }

    FunctionInfo info;
    info.name = sub->nameParts[0];
    info.line = subDecl->loc.first_line;
    info.column = subDecl->loc.first_column;
    if (sub->body != nullptr) {
        info.hasBody = true;
        info.node = sub;
    }

    // Тип результата и параметры
    if (!ReadSignature(sub, info)) return;

    auto found = SemanticTables::functions.find(info.name);
    if (found == SemanticTables::functions.end()) { // имя встретилось впервые
        if (SemanticTables::globals.count(info.name) > 0 || SemanticTables::constants.count(info.name) > 0 ||
            SemanticTables::types.count(info.name) > 0) {
                Console::Error(subDecl->loc.first_line, subDecl->loc.first_column, "Идентификатор '" + info.name + "' уже объявлен");
                return;
        }
        SemanticTables::functions[info.name] = info;
        return;
    }

    // Имя уже есть
    FunctionInfo& previous = found->second;
    if (previous.hasBody || !info.hasBody) { // Если до этого не был forward
        Console::Error(subDecl->loc.first_line, subDecl->loc.first_column, "Подпрограмма '" + info.name + "' объявлена повторно");
        return;
    }
    if (!previous.SameSignature(info)) { // Должна быть одинаковая сигнатура
        Console::Error(subDecl->loc.first_line, subDecl->loc.first_column, "Заголовок '" + info.name + "' не совпадает с forward-объявлением");
        return;
    }
    if (!previous.SameParamNames(info)) { // Имена параметров должны совпадать
        Console::Error(subDecl->loc.first_line, subDecl->loc.first_column, "Имена параметров '" + info.name + "' не совпадают с forward-объявлением");
        return;
    }
    previous.hasBody = true;
    previous.node = sub;
}

// Читает параметры подпрограммы
bool SemanticAnalyzer::ReadParams(SubroutineNode* sub, FunctionInfo& info) {
    for (int i = 0; i < sub->params.size(); i++) {
        ParamNode* group = sub->params[i];

        ParamInfo param;

        // Определяем вид параметра
        if (group->nodeType == ENUM_PARAM_VAR) param.mode = ENUM_PASS_VAR;
        else if (group->nodeType == ENUM_PARAM_CONST) param.mode = ENUM_PASS_CONST;
        else param.mode = ENUM_PASS_VALUE;

        if (group->paramType == nullptr) {
            Console::Error(group->loc.first_line, group->loc.first_column, "Параметр без типа не поддерживается");
            return false;
        }

        // Определяем тип
        if (!ResolveType(group->paramType, param.type)) return false;
        param.defaultValue = group->defaultValue;

        for (int j = 0; j < group->names.size(); j++) {
            for (int k = 0; k < info.params.size(); k++) { // имя параметра не должно повторяться
                if (info.params[k].name == group->names[j]) {
                    Console::Error(group->loc.first_line, group->loc.first_column, "Параметр '" + group->names[j] + "' объявлен повторно");
                    return false;
                }
            }
            param.name = group->names[j];
            info.params.push_back(param);
        }
    }
    return true;
}

// Разбирает тело класса
void SemanticAnalyzer::DeclareClassMembers(const std::string& className, TypeNode* classType) {
    ClassInfo& classInfo = SemanticTables::classes[className]; // находим запись о классе

    LinkParent(classInfo); // связываем с родителем

    for (int i = 0; i < classType->members.size(); i++) {
        DeclNode* member = classType->members[i];

        if (member->nodeType == ENUM_DECL_FIELD) {
            DeclareField(classInfo, member->fieldNames, member->declType);
        } else if (member->nodeType == ENUM_DECL_VAR_SECTION) { // var секция (то же самое)
            for (int j = 0; j < member->items.size(); j++) {
                DeclareField(classInfo, member->items[j]->varNames, member->items[j]->declType);
            }
        } else if (member->nodeType == ENUM_DECL_CONST_SECTION || member->nodeType == ENUM_DECL_TYPE_SECTION) {
            // TODO
        } else if (member->nodeType == ENUM_DECL_METHOD) {
            DeclareMethod(classInfo, member->subroutine);
        }
        // TODO
    }

    DeclareGeneratedConstructors(classInfo); // добавляем конструкторы, которые создает компилятор
    classInfo.isMembersDeclared = true; // теперь от класса можно наследоваться
}

// Находит родителя класса и сохраняет ссылку на него
void SemanticAnalyzer::LinkParent(ClassInfo& classInfo) {
    // Родитель не указан
    if (classInfo.parentName == "") return;

    auto found = SemanticTables::classes.find(classInfo.parentName);
    if (found == SemanticTables::classes.end()) { // такого класса нет
        Console::Error(classInfo.line, classInfo.column, "Родительский класс '" + classInfo.parentName + "' не найден");
        return;
    }

    if (!found->second.isMembersDeclared) { // класс есть, но объявлен ниже
        Console::Error(classInfo.line, classInfo.column, "Родительский класс '" + classInfo.parentName + "' должен быть объявлен раньше");
        return;
    }

    classInfo.parent = &found->second;
}

// Добавляет в класс поля одной группы
void SemanticAnalyzer::DeclareField(ClassInfo& classInfo, const std::vector<std::string>& names, TypeNode* typeNode) {
    DataType type;
    if (!ResolveType(typeNode, type)) return; // тип один на всю группу

    for (int i = 0; i < names.size(); i++) {
        for (int j = 0; j < classInfo.fields.size(); j++) {
            if (classInfo.fields[j].name == names[i]) { // если повтор имени в этом классе
                Console::Error(typeNode->loc.first_line, typeNode->loc.first_column, "Поле '" + names[i] + "' класса " + classInfo.name + " объявлено повторно");
                return;
            }
        }

        // поле называется так же, как метод
        if (classInfo.FindOwnMethod(names[i]) != nullptr) {
            Console::Error(typeNode->loc.first_line, typeNode->loc.first_column, "Имя '" + names[i] + "' в классе '" + classInfo.name + "' уже занято методом");
            return;
        }

        // поле уже есть у предка
        if (classInfo.parent != nullptr && classInfo.parent->FindField(names[i]) != nullptr) {
            Console::Error(typeNode->loc.first_line, typeNode->loc.first_column, "Поле '" + names[i] + "' уже объявлено в родительском классе");
            return;
        }
        if (classInfo.parent != nullptr && classInfo.parent->FindMethod(names[i]) != nullptr) { // имя занято методом предка
            Console::Error(typeNode->loc.first_line, typeNode->loc.first_column, "Имя поля '" + names[i] + "' уже занято методом родительского класса");
            return;
        }
        if (classInfo.parent == nullptr && names[i] == "create") { // конфликт с Create от TObject
            Console::Error(typeNode->loc.first_line, typeNode->loc.first_column, "Имя поля 'create' занято конструктором по умолчанию");
            return;
        }

        VariableInfo field;
        field.name = names[i];
        field.type = type;
        classInfo.fields.push_back(field);
    }
}

// Вид подпрограммы, тип результата и параметры
bool SemanticAnalyzer::ReadSignature(SubroutineNode* sub, FunctionInfo& info) {
    if (sub->nodeType == ENUM_SUB_FUNCTION) info.kind = ENUM_KIND_FUNCTION;
    else if (sub->nodeType == ENUM_SUB_CONSTRUCTOR) info.kind = ENUM_KIND_CONSTRUCTOR;
    else if (sub->nodeType == ENUM_SUB_DESTRUCTOR) info.kind = ENUM_KIND_DESTRUCTOR;
    else info.kind = ENUM_KIND_PROCEDURE;

    // Результат есть только у функции
    if (info.kind == ENUM_KIND_FUNCTION) {
        if (!ResolveType(sub->returnType, info.returnType)) return false;
    } else {
        info.returnType = DataType::Void();
    }

    return ReadParams(sub, info);
}

// Метод, объявленный внутри класса
void SemanticAnalyzer::DeclareMethod(ClassInfo& classInfo, SubroutineNode* sub) {
    if (sub->nameParts.size() > 1) {
        Console::Error(sub->loc.first_line, sub->loc.first_column, "Имя метода внутри класса не должно содержать имя класса");
        return;
    }

    FunctionInfo method;
    method.name = sub->nameParts[0];
    method.line = sub->loc.first_line;
    method.column = sub->loc.first_column;
    if (!ReadSignature(sub, method)) return;
    if (!ReadMethodModifiers(sub, method)) return;

    // Имя не должно совпадать с другим методом или полем этого класса
    if (classInfo.FindOwnMethod(method.name) != nullptr || classInfo.FindOwnField(method.name) != nullptr) {
        Console::Error(sub->loc.first_line, sub->loc.first_column, "Имя '" + method.name + "' в классе объявлено повторно");
        return;
    }

    // Конструкторы и деструкторы проверять на совпадение с предком не нужно
    bool isConstructorOrDestructor = (method.kind == ENUM_KIND_CONSTRUCTOR || method.kind == ENUM_KIND_DESTRUCTOR);

    // Если у предка уже есть метод с таким именем, это должно быть переопределение
    FunctionInfo* inherited = nullptr;
    if (classInfo.parent != nullptr) inherited = classInfo.parent->FindMethod(method.name);

    if (!isConstructorOrDestructor) {
        if (inherited != nullptr) {
            if (!method.isOverride) { // TODO warning
                Console::Error(sub->loc.first_line, sub->loc.first_column, "Метод '" + method.name + "' уже есть у предка, нужен override");
                return;
            }
            if (!inherited->isVirtual) {
                Console::Error(sub->loc.first_line, sub->loc.first_column, "Метод '" + method.name + "' у предка не virtual, переопределить его нельзя");
                return;
            }
            if (!inherited->SameSignature(method)) {
                Console::Error(sub->loc.first_line, sub->loc.first_column, "Сигнатура метода '" + method.name + "' не совпадает с методом предка");
                return;
            }
        } else if (method.isOverride) {
            Console::Error(sub->loc.first_line, sub->loc.first_column, "Метод '" + method.name + "' помечен override, но у предков такого метода нет");
            return;
        }
    }

    if (method.isAbstract) {
        classInfo.isAbstract = true; // класс абстрактный
    }

    classInfo.methods.push_back(method);
}

// Читает модификаторы (virtual, override, abstract)
bool SemanticAnalyzer::ReadMethodModifiers(SubroutineNode* sub, FunctionInfo& method) {
    for (int i = 0; i < sub->modifiers.size(); i++) {
        const std::string& modifier = sub->modifiers[i];
        if (modifier == "virtual") method.isVirtual = true;
        else if (modifier == "override") method.isOverride = true;
        else if (modifier == "abstract") method.isAbstract = true;
        else {
            Console::Error(sub->loc.first_line, sub->loc.first_column, "Модификатор '" + modifier + "' не поддерживается");
            return false;
        }
    }

    if (method.isVirtual && method.isOverride) {
        Console::Error(sub->loc.first_line, sub->loc.first_column, "Метод '" + method.name + "' не может быть одновременно virtual и override");
        return false;
    }
    if (method.isAbstract && !method.isVirtual && !method.isOverride) {
        Console::Error(sub->loc.first_line, sub->loc.first_column, "abstract допустим только вместе с virtual или override");
        return false;
    }
    return true;
}

// Реализация метода вне класса
void SemanticAnalyzer::BindMethodBody(SubroutineNode* sub) {
    if (sub->nameParts.size() != 2) { // TODO подумать над вложенными
        Console::Error(sub->loc.first_line, sub->loc.first_column, "Недопустимое имя подпрограммы: ожидается 'Класс.Метод'");
        return;
    }
    std::string className = sub->nameParts[0];  // Название класса
    std::string methodName = sub->nameParts[1]; // Название метода

    // Класс должен существовать и быть определен
    if (SemanticTables::classes.count(className) == 0 || !SemanticTables::classes[className].isDefined) {
        Console::Error(sub->loc.first_line, sub->loc.first_column, "Класс '" + className + "' не найден");
        return;
    }
    ClassInfo& classInfo = SemanticTables::classes[className];

    // Метод должен быть объявлен внутри класса
    FunctionInfo* declared = classInfo.FindOwnMethod(methodName);
    if (declared == nullptr) {
        Console::Error(sub->loc.first_line, sub->loc.first_column, "Метод '" + methodName + "' не объявлен в классе '" + className + "'");
        return;
    }

    // Проверяем что не указаны модификаторы
    if (sub->modifiers.size() > 0) {
        Console::Error(sub->loc.first_line, sub->loc.first_column, "Модификаторы указываются только при объявлении метода в классе");
        return;
    }

    // Читаем заголовок реализации так же, как у обычной подпрограммы
    FunctionInfo impl;
    impl.name = methodName;
    if (!ReadSignature(sub, impl)) return;

    if (impl.kind != declared->kind) {
        Console::Error(sub->loc.first_line, sub->loc.first_column, "Вид метода '" + className + "." + methodName + "' не совпадает с объявлением в классе");
        return;
    }
    if (!declared->SameSignature(impl)) {
        Console::Error(sub->loc.first_line, sub->loc.first_column, "Заголовок метода '" + methodName + "' не совпадает с объявлением в классе");
        return;
    }
    if (!declared->SameParamNames(impl)) {
        Console::Error(sub->loc.first_line, sub->loc.first_column, "Имена параметров метода '" + methodName + "' не совпадают с объявлением в классе");
        return;
    }
    if (declared->isAbstract) {
        Console::Error(sub->loc.first_line, sub->loc.first_column, "У абстрактного метода '" + methodName + "' не может быть тела");
        return;
    }
    if (declared->hasBody) {
        Console::Error(sub->loc.first_line, sub->loc.first_column, "Метод '" + className + "." + methodName + "' реализован повторно");
        return;
    }

    declared->hasBody = true;
    declared->node = sub;
}

// Проверяет, что у всех неабстрактных методов есть телоээээ
void SemanticAnalyzer::CheckMethodsImplemented() {
    for (auto it = SemanticTables::classes.begin(); it != SemanticTables::classes.end(); ++it) {
        ClassInfo& classInfo = it->second;
        for (int i = 0; i < classInfo.methods.size(); i++) {
            FunctionInfo& method = classInfo.methods[i];
            if (!method.isAbstract && !method.hasBody) {
                Console::Error(method.line, method.column, "Метод '" + classInfo.name + "." + method.name + "' объявлен, но не реализован");
            }
        }
    }
}

// Добавляет конструкторы, которые есть у класса по умолчанию
void SemanticAnalyzer::DeclareGeneratedConstructors(ClassInfo& classInfo) {
    // Корневой класс - единственный унаследованный конструктор - Create без параметров
    if (classInfo.parent == nullptr) {
        // Есть метод или поле с именем create
        if (classInfo.FindOwnMethod("create") != nullptr || classInfo.FindOwnField("create") != nullptr) return;

        FunctionInfo constructor;
        constructor.name = "create";
        constructor.kind = ENUM_KIND_CONSTRUCTOR;
        constructor.returnType = DataType::Void();
        constructor.hasBody = true;
        constructor.isGenerated = true;
        classInfo.methods.push_back(constructor);
        return;
    }

    // Потомок - копируем конструкторы родителя, имена которых класс сам не объявил
    ClassInfo* parent = classInfo.parent;
    for (int i = 0; i < parent->methods.size(); i++) {
        FunctionInfo& parentMethod = parent->methods[i];
        if (parentMethod.kind == ENUM_KIND_CONSTRUCTOR) {
            // Имя не закрыто собственным методом или полем класса
            if (classInfo.FindOwnMethod(parentMethod.name) == nullptr && classInfo.FindOwnField(parentMethod.name) == nullptr) {
                FunctionInfo copy = parentMethod;   // копируем с тем же именем и теми же параметрами
                copy.hasBody = true;
                copy.isGenerated = true;
                classInfo.methods.push_back(copy);
            }
        }
    }
}




// Проход с разбором тел подпрограмм, методов и главного блока
void SemanticAnalyzer::AnalyzeBodies(ProgramNode* root) {
    DeclNode* decls = root->block->declarations;

    // Идем по объявлениям в порядке текста программы
    if (decls) {
        for (int i = 0; i < decls->items.size(); i++) {
            DeclNode* item = decls->items[i];
            if (item->nodeType == ENUM_DECL_SUBROUTINE && item->subroutine->body != nullptr) {
                AnalyzeSubroutine(item->subroutine);
            }
        }
    }

    // Главный блок: его переменные глобальные, локальных нет
    currentClass = nullptr;
    currentFunction = nullptr;
}

// Находит запись таблицы для подпрограммы (и класс если это реализация метода)
FunctionInfo* SemanticAnalyzer::FindFunctionInfo(SubroutineNode* sub, ClassInfo*& owner) {
    owner = nullptr;
    if (sub->nameParts.size() == 2) { // если метод
        owner = &SemanticTables::classes.at(sub->nameParts[0]);
        return owner->FindOwnMethod(sub->nameParts[1]);
    }
    return &SemanticTables::functions.at(sub->nameParts[0]);
}

// Разбирает одну подпрограмму (заполняет таблицу локальных переменных)
void SemanticAnalyzer::AnalyzeSubroutine(SubroutineNode* sub) {
    ClassInfo* owner = nullptr;
    FunctionInfo* info = FindFunctionInfo(sub, owner);

    currentClass = owner;
    currentFunction = info;
    info->locals.clear();

    int line = sub->loc.first_line;
    int column = sub->loc.first_column;

    // У метода в нулевом слоте лежит Self
    if (owner != nullptr) {
        AddLocal("self", DataType::Class(owner->name), ENUM_PASS_VALUE, true, line, column);
    }

    // Параметры
    for (int i = 0; i < info->params.size(); i++) {
        ParamInfo& param = info->params[i];
        if (!AddLocal(param.name, param.type, param.mode, true, line, column)) return;
    }

    // Результат функции (Result)
    if (info->kind == ENUM_KIND_FUNCTION) {
        if (!AddLocal("result", info->returnType, ENUM_PASS_VALUE, false, line, column)) return;
    }

    // Переменные из раздела var тела
    DeclareLocals(sub->body->declarations);

    PrintLocals(sub, *info, owner);

    // TODO разбор операторов тела
}

// Добавляет локальную переменную
bool SemanticAnalyzer::AddLocal(const std::string& name, const DataType& type, PassMode mode, bool isParam, int line, int column) {
    if (currentFunction->FindLocal(name) != nullptr) {
        Console::Error(line, column, "Идентификатор '" + name + "' уже объявлен в подпрограмме");
        return false;
    }

    LocalInfo local;
    local.name = name;
    local.type = type;
    local.mode = mode;
    local.isParam = isParam;
    local.slot = currentFunction->locals.size();
    currentFunction->locals.push_back(local);
    return true;
}

// Разбирает объявления внутри подпрограммы
void SemanticAnalyzer::DeclareLocals(DeclNode* decls) {
    if (!decls) return;

    for (int i = 0; i < decls->items.size(); i++) {
        DeclNode* section = decls->items[i];
        if (section->nodeType == ENUM_DECL_VAR_SECTION) {
            for (int j = 0; j < section->items.size(); j++) {
                DeclareLocalVariable(section->items[j]);
            }
        } else {
            // TODO доделать или не поддерживаем
        }
    }
}

void SemanticAnalyzer::DeclareLocalVariable(DeclNode* varDecl) {
    DataType type; // Тип локалки
    if (!ResolveType(varDecl->declType, type)) return;

    // Перебираем все имена в объявлении
    for (int i = 0; i < varDecl->varNames.size(); i++) {
        if (!AddLocal(varDecl->varNames[i], type, ENUM_PASS_VALUE, false, varDecl->loc.first_line, varDecl->loc.first_column)) return;
    }
}

void SemanticAnalyzer::PrintLocals(SubroutineNode* sub, FunctionInfo& info, ClassInfo* owner) {
    std::string title = (owner != nullptr) ? owner->name + "." + info.name : info.name;
    std::cout << "Локальные переменные " << title << ":" << std::endl;
    for (int i = 0; i < info.locals.size(); i++) {
        LocalInfo& local = info.locals[i];
        std::cout << "  [" << local.slot << "] " << local.name << " : " << local.type.ToString() << std::endl;
    }
}


