{ EXPECT: error, повторное имя параметра }
{ Функция: SemanticAnalyzer::ReadParams }

program DuplicateParam;

procedure P(a: integer; a: real);
begin end;

begin end.
