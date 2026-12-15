{ EXPECT: error, условие оператора if не имеет тип boolean }

program BadCondition;

var
  i: integer;

begin
  if i then
    i := 1
end.
