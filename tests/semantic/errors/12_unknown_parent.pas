{ EXPECT: error, неизвестный родительский класс "TBase" }
{ Функция: SemanticAnalyzer::LinkParent }

program UnknownParent;

type
  TChild = class(TBase)
    x: integer;
  end;

begin
end.
