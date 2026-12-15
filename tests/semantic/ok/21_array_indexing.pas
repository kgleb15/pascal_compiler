{ EXPECT: ok }

program ArrayIndexing;

type
  TLine = array[1..5] of integer;
  TGrid = array[1..3, 0..2] of integer;
  TNested = array[1..2] of array[1..3] of integer;

var
  line: TLine;
  grid: TGrid;
  nested: TNested;
  i, j: integer;

begin
  i := 2;
  j := 1;
  line[i] := 10;
  line[1] := line[i] + 1;
  grid[i, j] := 20;
  grid[1, 2] := line[i];
  nested[i][j] := grid[1, 2];
  i := line[2] + nested[1][3]
end.
