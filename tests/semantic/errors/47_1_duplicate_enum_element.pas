{ EXPECT: error, повторный элемент перечисления }
{ Функция: SemanticAnalyzer::DeclareEnum }

program DuplicateEnumElement;

type
  TColor = (red, red);

begin end.
