{ EXPECT: error, повторное имя метода в классе }
{ Функция: SemanticAnalyzer::DeclareMethod }

program DuplicateMethod;

type
  TC = class
    procedure Foo;
    procedure Foo;
  end;

procedure TC.foo;
begin end;

begin end.
