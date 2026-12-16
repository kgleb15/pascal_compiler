{ EXPECT: error, override метода, который у предка не virtual }
{ Функция: SemanticAnalyzer::DeclareMethod }

program OverrideNotVirtual;

type
  TParent = class
    procedure Foo;
  end;

  TChild = class(TParent)
    procedure Foo; override;
  end;

procedure TParent.Foo;
begin end;

begin end.
