{ EXPECT: ok }

program SubrangeTypes;

type
  TDigit = 1..5;
  TLetter = 'a'..'z';
  TSmall = -3..3;

var
  digit: TDigit;
  letter: TLetter;
  small: TSmall;
  letters: array['a'..'z'] of integer;

begin
  digit := 1;
  letter := 'z';
  small := -2;
  letters['b'] := digit
end.
