{ EXPECT: error, abstract без virtual или override }
{ Функция: SemanticAnalyzer::ReadMethodModifiers }

program AbstractAlone;

type
  TC = class
    procedure Foo; abstract;
  end;

begin end.
