{ EXPECT: error, вещественное значение присвоено переменной типа integer }

program RealToInteger;

var
  i: integer;
  r: real;

begin
  r := 1.5;
  i := r
end.
