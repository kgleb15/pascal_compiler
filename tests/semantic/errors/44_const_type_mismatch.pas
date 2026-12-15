{ EXPECT: error, тип значения не подходит к типу константы }
{ Функция: SemanticAnalyzer::DeclareConstant }

program ConstTypeMismatch;

const
  A: integer = 'abc';

begin end.
