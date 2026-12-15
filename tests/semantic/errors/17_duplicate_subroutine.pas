{ EXPECT: error, повторное объявление подпрограммы "Run" с теми же параметрами }
{ Функция: SemanticAnalyzer::DeclareSubroutine }

program DuplicateSubroutine;

procedure Run(x: integer);
begin
end;

procedure Run(x: integer);
begin
end;

begin
  Run(1)
end.
