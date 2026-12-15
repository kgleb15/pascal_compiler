{ EXPECT: error, реализация метода "Move", которого нет в классе TPoint }

program MissingMethod;

type
  TPoint = class
    x: integer;
  end;

procedure TPoint.Move(dx: integer);
begin
  x := x + dx
end;

begin
end.
