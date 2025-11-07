%{
#include <stdio.h>
#include <stdlib.h>
int yylex();
void yyerror(const char *s);
%}

%token id num
%left '+' '-'
%left '*' '/'

%%

stmt:
    expression { printf("\nValid Expression"); }
;

expression:
	  expression '+' expression    
    | expression '-' expression    
    | expression '*' expression    
    | expression '/' expression 
        { 
          if($3 == 0) { yyerror("Division by zero"); $$ = 0; }
        }
    | num
    | id
;

%%

int main() {
    printf("Enter the expression: ");
    yyparse();
    return 0;
}

void yyerror(const char *s) {
    printf("\nInvalid expression: %s\n", s);
	exit(1);
}