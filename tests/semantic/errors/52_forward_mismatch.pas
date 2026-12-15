{ EXPECT: error, заголовок не совпадает с forward-объявлением }
{ Функция: SemanticAnalyzer::DeclareSubroutine }

program ForwardMismatch;

procedure P(x: integer); forward;

procedure P(x: real);
begin end;

procedure P(x: integer);
begin end;

begin end.
