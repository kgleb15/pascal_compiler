{ EXPECT: error, заголовок метода не совпадает с объявлением }
{ Функция: SemanticAnalyzer::BindMethodBody }

program MethodSignatureMismatch;

type
  TC = class
    procedure Foo(x: integer);
  end;

procedure TC.Foo(x: real);
begin end;

procedure TC.foo(x: integer);
begin end;

begin end.
