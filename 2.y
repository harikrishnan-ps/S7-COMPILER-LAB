%{
#include<stdio.h>
#include<stdlib.h>

int yylex();
int yyerror(char *s);
%}

%token id invalid

%%
input:
id {printf("\nValid Identifier");} 
| invalid {printf("\nInvalid Identifier");}
;

%%

int main(){
	printf("Enter statement: ");
	yyparse();
	return 0;
}

int yyerror(char *s){
return 1;
}