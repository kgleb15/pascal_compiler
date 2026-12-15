{ EXPECT: ok }

program EnumTypes;

type
  TColor = (red, green, blue);
  TShade = red..blue;

var
  color: TColor;
  palette: array[red..blue] of integer;
  shade: TShade;

begin
  color := TColor.red;
  palette[green] := 1;
  shade := TColor.blue
end.
