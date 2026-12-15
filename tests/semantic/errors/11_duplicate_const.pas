{ EXPECT: error, повторное объявление константы "Value" }
{ Функция: SemanticAnalyzer::DeclareConstant }

program DuplicateConst;

const
  Value = 1;
  Value = 2;

begin
end.
