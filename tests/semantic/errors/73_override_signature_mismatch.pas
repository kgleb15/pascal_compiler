{ EXPECT: error, сигнатура override-метода не совпадает с методом предка }
{ Функция: SemanticAnalyzer::DeclareMethod }

program OverrideSignatureMismatch;

type
  TParent = class
    procedure Foo(x: integer); virtual;
  end;

  TChild = class(TParent)
    procedure Foo(x: real); override;
  end;

procedure TParent.Foo(x: integer);
begin end;

begin end.
