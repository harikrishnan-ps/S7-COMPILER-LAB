%{
#include <stdio.h>
#include <stdlib.h>

int yylex();
void yyerror(const char* s);
%}

%token num
%left '+' '-'
%left '*' '/'

%%

stmt: 
    expression { printf("\nResult: %d\n", $1); }
;

expression:
      '(' expression ')' { $$ = $2; }
    | expression '+' expression { $$ = $1 + $3; }
    | expression '-' expression { $$ = $1 - $3; }
    | expression '*' expression { $$ = $1 * $3; }
    | expression '/' expression {
          if ($3 == 0) {
              yyerror("Error! Division by zero");
          } else {
              $$ = $1 / $3;
          }
      }
    | num
;

%%

int main() {
    printf("Enter expression to evaluate: ");
    yyparse();
    return 0;
}

void yyerror(const char* s) {
    printf("\n%s\n", s);
    exit(1);
}
