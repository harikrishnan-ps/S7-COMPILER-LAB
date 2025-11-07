%{
#include "2.tab.h"
#include <stdio.h>
#include <stdlib.h>
%}


%%

[a-zA-Z][a-zA-Z0-9]* { return id;}
.|\n {return invalid;}

%%

int yywrap(){
return 0;
}