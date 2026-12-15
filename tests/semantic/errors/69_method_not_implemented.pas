{ EXPECT: error, метод объявлен, но не реализован }
{ Функция: SemanticAnalyzer::CheckMethodsImplemented }

program MethodNotImplemented;

type
  TC = class
    procedure Foo;
  end;

begin end.
