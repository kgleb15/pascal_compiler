{ EXPECT: error, повторное объявление константы "Value" }

program DuplicateConst;

const
  Value = 1;
  Value = 2;

begin
end.
