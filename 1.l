%{
#include "1.tab.h"
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

extern int yylval;
%}

%%

[a-zA-Z_][a-zA-Z0-9]* {
    return id;
}

[0-9]+ {
    return num;
}

[\t]+ ;          /* Ignore tabs */
[ ]+  ;          /* Ignore spaces */
\n     { return 0; }
.      { return yytext[0]; }

%%

int yywrap() {
    return 1;
}
