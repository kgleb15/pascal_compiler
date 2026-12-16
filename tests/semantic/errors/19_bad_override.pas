{ EXPECT: error, override метода "Move", которого нет у предка }
{ Функция: SemanticAnalyzer::DeclareMethod }

program BadOverride;

type
  TShape = class
    x: integer;
  end;

  TSquare = class(TShape)
    procedure Move(dx: integer); override;
  end;

procedure TSquare.Move(dx: integer);
begin
  x := x + dx
end;

begin
end.
