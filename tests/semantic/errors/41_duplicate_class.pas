{ EXPECT: error, повторное объявление класса }
{ Функция: SemanticAnalyzer::RegisterClassName }

program DuplicateClass;

type
  TA = class end;
  TA = class end;

begin end.
