{ EXPECT: error, недопустимое имя подпрограммы }
{ Функция: SemanticAnalyzer::BindMethodBody }

program TooManyDots;

procedure A.B.C;
begin end;

begin end.
