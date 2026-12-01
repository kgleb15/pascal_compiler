{ EXPECT: ok }

program ArrayTypes;

const
  Rows = 3;
  Cols = 4;

type
  TLine = array[1..10] of integer;
  TGrid = array[1..Rows, 0..Cols] of integer;
  TNested = array[1..3] of array[0..4] of integer;
  TDyn = array of integer;

var
  line: TLine;
  grid: TGrid;
  nested: TNested;
  dyn: TDyn;

begin
  line[1] := 1;
  grid[1, 0] := 2;
  nested[1][0] := 3;
  dyn[0] := 4
end.
