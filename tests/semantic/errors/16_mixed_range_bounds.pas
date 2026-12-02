{ EXPECT: error, границы диапазона разных типов: число и символ }

program MixedRangeBounds;

type
  TBad = 1..'a';

var
  value: TBad;

begin
  value := 1
end.
