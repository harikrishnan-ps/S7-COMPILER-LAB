%{
#include "3.tab.h"
#include <stdio.h>
#include <stdlib.h>
%}

%%

[0-9]+ {yylval=atoi(yytext);return num;}
[ \t]+ ;
\n {return 0;}
. {return yytext[0];}
%%

int yywrap(){
	return 1;
}

