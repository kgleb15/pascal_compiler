{ EXPECT: error, границы диапазона разных типов: число и символ }
{ Функция: SemanticAnalyzer::ResolveRange }

program MixedRangeBounds;

type
  TBad = 1..'a';

var
  value: TBad;

begin
  value := 1
end.
