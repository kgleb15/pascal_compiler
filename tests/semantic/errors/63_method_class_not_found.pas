{ EXPECT: error, класс метода не найден }
{ Функция: SemanticAnalyzer::BindMethodBody }

program MethodClassMissing;

procedure TMissing.Foo;
begin end;

begin end.
