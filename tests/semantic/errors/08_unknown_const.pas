{ EXPECT: error, неизвестное имя "Missing" в константном выражении }

program UnknownConstant;

const
  Base = 10;
  Total = Base + Missing;

var
  value: integer;

begin
  value := Total
end.
