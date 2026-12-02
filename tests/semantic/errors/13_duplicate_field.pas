{ EXPECT: error, повторное объявление поля "x" в классе }

program DuplicateField;

type
  TPoint = class
    x: integer;
    x: real;
  end;

begin
end.
