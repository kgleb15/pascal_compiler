{ EXPECT: error, индексирование переменной, не являющейся массивом }

program IndexNonArray;

var
  i: integer;

begin
  i := 1;
  i[1] := 2
end.
