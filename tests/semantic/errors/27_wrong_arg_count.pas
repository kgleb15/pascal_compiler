{ EXPECT: error, вызов функции Sum с неверным числом аргументов }

program WrongArgCount;

function Sum(a, b: integer): integer;
begin
  Result := a + b
end;

begin
  Sum(1)
end.
