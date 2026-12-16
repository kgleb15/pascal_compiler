{ EXPECT: error, поле с таким именем есть в родительском классе }
{ Функция: SemanticAnalyzer::DeclareField }

program ParentDeclaredLater;

type
  TParent = class
  a: Integer;
  end;
  TChild = class(TParent)
  a: Integer;
  end;

begin end.
