{ EXPECT: error, присваивание переменной цикла for }

program AssignToForVariable;

var
  i: integer;

begin
  for i := 1 to 10 do
    i := 5
end.
