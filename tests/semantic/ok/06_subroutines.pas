{ EXPECT: ok }

program Subroutines;

var
  total: integer;

procedure Swap(var a, b: integer);
var
  t: integer;
begin
  t := a;
  a := b;
  b := t
end;

function Max3(const a, b, c: integer): integer;
begin
  if a > b then
    if a > c then
      Max3 := a
    else
      Max3 := c
  else if b > c then
    Max3 := b
  else
    Max3 := c
end;

procedure Later; forward;

procedure Outer(n: integer);
  procedure Inner(m: integer);
  begin
    total := total + m
  end;
begin
  Inner(n)
end;

procedure Later;
begin
  Outer(1)
end;

begin
  Swap(total, total);
  total := Max3(1, 2, 3);
  Later
end.
