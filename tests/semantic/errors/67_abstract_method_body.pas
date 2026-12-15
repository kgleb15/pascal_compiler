{ EXPECT: error, у абстрактного метода есть тело }
{ Функция: SemanticAnalyzer::BindMethodBody }

program AbstractMethodBody;

type
  TC = class
    procedure Foo; virtual; abstract;
  end;

procedure TC.Foo;
begin end;

begin end.
