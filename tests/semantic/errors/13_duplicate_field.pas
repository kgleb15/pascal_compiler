{ EXPECT: error, повторное объявление поля "x" в классе }
{ Функция: SemanticAnalyzer::DeclareField }

program DuplicateField;

type
  TPoint = class
    x: integer;
    x: real;
  end;

begin
end.
