{ EXPECT: ok }

program MixedArithmetic;

var
  i: integer;
  r: real;
  ch: char;
  s: string;

begin
  i := 2 + 3 * 4;
  i := i div 2 mod 5;
  i := i - 1;
  r := i + 0.5;
  r := i * 2;
  r := i / 2;
  ch := 'a';
  s := 'hello';
  s := s + ' world';
  r := r + i
end.
