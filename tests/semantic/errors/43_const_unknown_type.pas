{ EXPECT: error, неизвестный тип у константы }
{ Функция: SemanticAnalyzer::DeclareConstant }

program ConstUnknownType;

const
  A: TMissing = 1;

begin end.
