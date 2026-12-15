{ EXPECT: ok }

program ClassMethods;

type
  TShape = class
    x: integer;
    constructor Create(ax: integer);
    procedure Move(dx: integer); virtual;
    function Area: real; virtual;
  end;

  TSquare = class(TShape)
    side: integer;
    constructor Create(ax, aside: integer);
    procedure Move(dx: integer); override;
    function Area: real; override;
  end;

constructor TShape.Create(ax: integer);
begin
  x := ax
end;

procedure TShape.Move(dx: integer);
begin
  x := x + dx
end;

function TShape.Area: real;
begin
  Area := 0
end;

constructor TSquare.Create(ax, aside: integer);
begin
  inherited Create(ax);
  side := aside
end;

procedure TSquare.Move(dx: integer);
begin
  inherited Move(dx);
  side := side + dx
end;

function TSquare.Area: real;
begin
  Area := side * side
end;

var
  shape: TSquare;

begin
  shape := TSquare.Create(1, 2);
  shape.Move(3)
end.
