{ EXPECT: error, forward-класс "TNode" объявлен, но не определен }
{ Функция: SemanticAnalyzer::RegisterClassNames }

program ForwardOnly;

type
  TNode = class;

var
  node: TNode;

begin
end.
