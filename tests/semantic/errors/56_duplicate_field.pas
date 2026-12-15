{ EXPECT: error, поле названо так же, как метод }
{ Функция: SemanticAnalyzer::DeclareField }

program FieldNamedAsMethod;

type
  TC = class
    procedure foo;
    var foo: integer;
  end;

procedure TC.foo;
begin end;

begin end.
