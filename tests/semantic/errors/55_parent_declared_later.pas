{ EXPECT: error, родительский класс объявлен позже потомка }
{ Функция: SemanticAnalyzer::LinkParent }

program ParentDeclaredLater;

type
  TChild = class(TParent)
  end;
  TParent = class
  end;

begin end.
