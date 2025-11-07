%{
#include<stdio.h>
%}

%%
abc {printf("ABC");}
. {ECHO;}
\n {ECHO;}
%%

int yywrap() {}

int main()
{
    yylex();
    return 0;
}
