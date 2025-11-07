%{
#include <stdio.h>
%}

%%
(aa)*b(bb)* {printf("Accepted\n");}
[ab]* {printf("Rejected\n");}
.* { printf("Invalid input\n"); }
\n {return 0;}

%%

int yywrap() {}

int main() {
    printf("Enter a string: ");
    yylex();
    return 0;
}
