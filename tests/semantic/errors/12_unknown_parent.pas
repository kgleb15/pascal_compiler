{ EXPECT: error, неизвестный родительский класс "TBase" }

program UnknownParent;

type
  TChild = class(TBase)
    x: integer;
  end;

begin
end.
