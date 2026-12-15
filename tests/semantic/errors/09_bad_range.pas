{ EXPECT: error, нижняя граница диапазона больше верхней }
{ Функция: SemanticAnalyzer::ResolveRange }

program BadRange;

type
  TDigit = 5..1;

var
  digit: TDigit;

begin
  digit := 5
end.
