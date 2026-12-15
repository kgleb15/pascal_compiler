{ EXPECT: error, повторное объявление переменной }
{ Функция: SemanticAnalyzer::DeclareVariable }

program DuplicateVariable;

var
  a: integer;
  a: real;

begin end.
