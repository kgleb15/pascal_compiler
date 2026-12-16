{ EXPECT: error, повторный элемент перечисления }
{ Функция: SemanticAnalyzer::DeclareEnum }

program DuplicateEnumElement;

const red: Integer = 1;

type
  TColor = (blue, red);

begin end.
