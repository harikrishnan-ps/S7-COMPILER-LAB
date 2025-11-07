%{
#include <stdio.h>
#include <string.h>
char s[20];
int i = 0,inv=0;
%}

%%
[01]     { s[i++] = yytext[0]; }
\n       { s[i] = '\0'; return 0; }
.        {inv=1;}
%%

int yywrap() { return 1; }

int main()
{
    printf("Enter a binary string: ");
    yylex();

    int l = strlen(s);
    if (inv)
       printf("invalid input\n");
    else if (s[l-2]== '1' || s[l-3]=='1') {
        printf("Accepted\n");
    } else {
        printf("Rejected\n");
    }

    return 0;
}
