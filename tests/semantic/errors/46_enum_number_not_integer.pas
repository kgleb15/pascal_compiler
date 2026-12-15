{ EXPECT: error, номер элемента перечисления не целое число }
{ Функция: SemanticAnalyzer::DeclareEnum }

program EnumNumber;

type
  TColor = (red := 1.5, green);

begin end.
