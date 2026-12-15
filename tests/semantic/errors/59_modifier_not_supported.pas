{ EXPECT: error, неизвестный модификатор метода }
{ Функция: SemanticAnalyzer::ReadMethodModifiers }

program UnknownModifier;

type
  TC = class
    procedure Foo; static;
  end;

begin end.
