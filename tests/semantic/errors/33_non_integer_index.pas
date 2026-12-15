{ EXPECT: error, индекс массива имеет не integer-тип }

program BadIndex;

var
  a: array[1..5] of integer;
  s: string;

begin
  s := 'abc';
  a[s] := 1
end.
