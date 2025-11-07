%{
int line_count=0;
int char_count=0;
int word_count=0;
%}
%%
\n {line_count++;}
[a-zA-Z0-9]+ {word_count++;char_count=char_count+yyleng;}
%%
int yywrap(){
    return 2;
}

int main(){
    yyin=fopen("text.txt","r");
    yylex();
    printf("lines:%d\n",line_count);
    printf("words:%d\n",word_count);
    printf("character:%d\n",char_count);
    return 0;
}