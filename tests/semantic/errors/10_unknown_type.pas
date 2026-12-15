{ EXPECT: error, неизвестный тип "TMissing" в объявлении переменной }
{ Функция: SemanticAnalyzer::ResolveType }

program UnknownType;

var
  value: TMissing;

begin
end.
