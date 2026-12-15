{ EXPECT: error, forward-подпрограмма объявлена, но не определена }
{ Функция: SemanticAnalyzer::DeclareGlobals }

program ForwardNotDefined;

procedure Later; forward;

begin end.
