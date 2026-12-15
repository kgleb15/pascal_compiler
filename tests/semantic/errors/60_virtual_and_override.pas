{ EXPECT: error, метод одновременно virtual и override }
{ Функция: SemanticAnalyzer::ReadMethodModifiers }

program VirtualAndOverride;

type
  TC = class
    procedure Foo; virtual; override;
  end;

begin end.
