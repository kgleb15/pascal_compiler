{ EXPECT: error, параметр без типа не поддерживается }
{ Функция: SemanticAnalyzer::ReadParams }

program ParamNoType;

procedure P(var a);
begin end;

begin end.
