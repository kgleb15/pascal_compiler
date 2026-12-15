{ EXPECT: error, модификатор указан у реализации метода }
{ Функция: SemanticAnalyzer::BindMethodBody }

program MethodImplModifier;

type
  TC = class
    procedure Foo;
  end;

procedure TC.Foo; override;
begin end;

procedure TC.foo;
begin end;

begin end.
