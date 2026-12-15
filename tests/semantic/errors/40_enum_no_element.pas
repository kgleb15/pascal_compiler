{ EXPECT: error, перечисление не содержит такого элемента }
{ Функция: ConstEvaluator::EvaluateEnumElement }

program BadEnumElement;

type
  TColor = (red, green, blue);

const
  C = TColor.pink;

begin end.
