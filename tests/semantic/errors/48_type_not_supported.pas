{ EXPECT: error, тип не поддерживается }
{ Функция: SemanticAnalyzer::ResolveType }

program ArrayOfEnum;

type
  TArr = array[1..2] of (red, green);

begin end.
