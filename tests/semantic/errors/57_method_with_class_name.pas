{ EXPECT: error, имя метода внутри класса содержит имя класса }
{ Функция: SemanticAnalyzer::DeclareMethod }

program MethodClassName;

type
  TC = class
    procedure TC.Foo;
  end;

begin end.
