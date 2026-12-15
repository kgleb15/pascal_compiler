{ EXPECT: error, неверный тип аргумента при вызове функции Double }

program WrongArgType;

function Double(x: integer): integer;
begin
  Result := x * 2
end;

begin
  Double('abc')
end.
