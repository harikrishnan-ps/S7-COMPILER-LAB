%{
int vow=0,con=0;
%}
%%
[aeiou] {vow++;}
[bcdfghjklmnpqrstvwxyzBCDFGHJKLMNPQRSTVWXYZ] {con++;}
%%
int yywrap(){
    return 2;
}

int main(){
    yyin=fopen("text.txt","r");
    yylex();
    printf("\nvowelcount:%d\nconscount:%d\n",vow,con);
    return 0;
}