{ EXPECT: error, повторное объявление типа }
{ Функция: SemanticAnalyzer::DeclareType }

program DuplicateType;

type
  TA = integer;
  TA = real;

begin end.
