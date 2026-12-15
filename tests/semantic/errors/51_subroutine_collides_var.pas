{ EXPECT: error, имя подпрограммы совпадает с переменной }
{ Функция: SemanticAnalyzer::DeclareSubroutine }

program SubroutineCollidesVariable;

var
  foo: integer;

procedure foo;
begin end;

begin end.
