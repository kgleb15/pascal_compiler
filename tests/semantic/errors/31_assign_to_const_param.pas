{ EXPECT: error, присваивание const-параметру }

program AssignToConstParam;

procedure Change(const x: integer);
begin
  x := 5
end;

begin
  Change(1)
end.
