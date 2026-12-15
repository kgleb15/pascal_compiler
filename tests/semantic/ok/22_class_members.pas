{ EXPECT: ok }

program ClassMembers;

type
  TShape = class
    x, y: integer;
    constructor Create;
    function Area: real; virtual;
    procedure Move(dx, dy: integer);
    function Scaled(k: integer): integer;
  end;

  TSquare = class(TShape)
    side: integer;
    function Area: real; override;
    function Scaled(k: integer): integer;
  end;

constructor TShape.Create;
begin
  x := 0;
  y := 0
end;

function TShape.Area: real;
begin
  Result := 0
end;

procedure TShape.Move(dx, dy: integer);
begin
  Self.x := Self.x + dx;
  Self.y := Self.y + dy
end;

function TShape.Scaled(k: integer): integer;
begin
  Result := x * k
end;

function TSquare.Area: real;
begin
  Result := side * side
end;

function TSquare.Scaled(k: integer): integer;
begin
  Result := inherited Scaled(k) + side
end;

var
  shape: TSquare;

begin
  shape := TSquare.Create;
  shape.Move(1, 2);
  shape.side := shape.Scaled(3);
  shape.x := shape.y
end.
