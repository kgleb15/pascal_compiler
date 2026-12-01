{ EXPECT: ok }

program ClassTypes;

type
  TPoint = class
    x, y: integer;
  end;

  TNode = class;

  TShape = class(TPoint)
    id: integer;
    center: TPoint;
    next: TNode;
  end;

  TNode = class
    value: integer;
  end;

var
  shape: TShape;
  point: TPoint;

begin
  shape.x := 1;
  shape.center := point;
  shape.next.value := 2
end.
