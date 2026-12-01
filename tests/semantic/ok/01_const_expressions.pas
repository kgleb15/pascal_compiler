{ EXPECT: ok }

program ConstExpressions;

const
  MinValue = 1;
  MaxValue = 100;
  Step = 2 + 3 * 4;
  Half: real = 0.5;
  Greeting = 'hello';
  Letter = 'a';
  Enabled = true;

var
  table: array[MinValue..MaxValue] of integer;
  ratio: real = Half;

begin
  table[MinValue] := MinValue + Step;
  ratio := ratio + Half
end.
