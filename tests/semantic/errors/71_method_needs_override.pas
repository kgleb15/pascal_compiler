{ EXPECT: error, метод уже есть у предка, но не помечен override }
{ Функция: SemanticAnalyzer::DeclareMethod }

program MethodNeedsOverride;

type
  TParent = class
    procedure Foo; virtual;
  end;

  TChild = class(TParent)
    procedure Foo;
  end;

procedure TParent.Foo;
begin end;

begin end.
