{ EXPECT: error, выражение не является константой }
{ Функция: ConstEvaluator::Evaluate }

program NotConstant;

const
  C = 1 = 2;

begin end.
