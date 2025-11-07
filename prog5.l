%{
#include <stdio.h>
int zc = 0,i=0;
%}

%%
0          { zc++; }
1          ;
.          { i = 1; } 
\n         { return 0; }
%%

int yywrap() { return 1; }

int main()
{
    printf("Enter a binary string: ");
    yylex();
    if (i)
        printf("invalid input\n");
    else if(zc <= 3)
        printf("Accepted\n");
    else
        printf("Rejected\n");
    return 0;
}
