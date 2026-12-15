{ EXPECT: error, вызов несуществующего метода "Fly" у объекта TPoint }

program UnknownMethod;

type
  TPoint = class
    x: integer;
  end;

var
  p: TPoint;

begin
  p.Fly
end.
