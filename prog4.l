%{
#include<stdio.h>
int line=1,word=0,chars=0;
%}

%%
"#include<stdio.h>" {printf("prerequisite:%s\n",yytext);}
("void"|"main"|"int")+ {printf("keywords:%s\n",yytext);}
[a-zA-Z_][a-zA-Z0-9_]* {printf("Identifiers :%s\n",yytext);}
[0-9]+ {printf("Number :%s\n",yytext);}
("=="|"!="|"<="|">="|"<"|">") {printf("relational operators:%s\n",yytext);}
("+"|"-"|"*"|"/"|"%") {printf("arithmetic operators:%s\n",yytext);}
"=" {printf("assignment operators:%s\n",yytext);}
[;(){}] {printf("Symbols:%s\n",yytext);}
[ \t\n] {/*ignore whitespace*/}
. {printf("symbols :%s\n",yytext);}
%%

int yywrap() {}

int main()
{
    yyin=fopen("text.txt","r");
    yylex();
    return 0;
}
