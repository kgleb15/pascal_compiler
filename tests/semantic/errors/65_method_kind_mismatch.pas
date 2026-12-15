{ EXPECT: error, вид метода не совпадает с объявлением }
{ Функция: SemanticAnalyzer::BindMethodBody }

program MethodKindMismatch;

type
  TC = class
    function Foo: integer;
  end;

procedure TC.Foo;
begin end;

function TC.foo: integer;
begin Foo := 0 end;

begin end.
