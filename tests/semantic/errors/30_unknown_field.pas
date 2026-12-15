{ EXPECT: error, обращение к несуществующему полю "size" класса TPoint }

program UnknownField;

type
  TPoint = class
    x: integer;
  end;

var
  p: TPoint;

begin
  p.size := 5
end.
