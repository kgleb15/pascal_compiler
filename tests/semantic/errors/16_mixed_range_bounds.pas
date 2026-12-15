{ EXPECT: error, границы диапазона разных типов: число и символ }
{ Функция: SemanticAnalyzer::ResolveRange }

program MixedRangeBounds;

type
  TBad = 1..'a';

begin end.
