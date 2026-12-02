{ EXPECT: error, forward-класс "TNode" объявлен, но не определен }

program ForwardOnly;

type
  TNode = class;

var
  node: TNode;

begin
end.
