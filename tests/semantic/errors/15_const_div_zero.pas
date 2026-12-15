{ EXPECT: error, деление на ноль в константном выражении }

program ConstDivisionByZero;

const
  Base = 10;
  Bad = Base div 0;

var
  value: integer;

begin
  value := Bad
end.
