{ EXPECT: error, метод реализован повторно }
{ Функция: SemanticAnalyzer::BindMethodBody }

program MethodImplementedTwice;

type
  TC = class
    procedure Foo;
  end;

procedure TC.Foo;
begin end;

procedure TC.Foo;
begin end;

begin end.
