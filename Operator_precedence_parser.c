#include<stdio.h>
#include<string.h>
#define MAX 100
char symbols[]={'i','+','-','*','/','(',')','$'};

char precedence[8][8] = {
/*         id   +   -   *   /   (   )   $  */
/* id */ { 'e','>','>','>','>','e','>','>' },
/*  + */ { '<','>','>','<','<','<','>','>' },
/*  - */ { '<','>','>','<','<','<','>','>' },
/*  * */ { '<','>','>','>','>','<','>','>' },
/*  / */ { '<','>','>','>','>','<','>','>' },
/*  ( */ { '<','<','<','<','<','<','=','e' },
/*  ) */ { 'e','>','>','>','<','e','>','>' },
/*  $ */ { '<','<','<','<','<','<','e','a' },
};

int getIndex(char c){
for (int i = 0; i < 8; i++ )
{
    if (symbols[i]==c)
        return i;
}
    return -1;
}

void printStack(char stack[], int top) {
    for (int i = 0; i <= top; i++)
        printf("%c", stack[i]);
}

int main()
{
    char input[MAX],stack[MAX];
    int top=0, ip=0;
    printf("Enter the expression:");
    scanf("%s",input);
    strcat(input,"$");
    stack[top]='$';
    printf("\n%-15s %-15s %-15s\n","Stack","Input","Action");
    while(1)
    {
        printStack(stack, top);
        for(int k=0; k<15-top;k++)
            printf(" ");
        printf("%s",&input[ip]);
        for(int k=0;k<16-strlen(&input[ip]);k++)
            printf(" ");
        int i;
        if(stack[top]=='E' && top>0)
            i=getIndex(stack[top-1]);
        else
            i=getIndex(stack[top]);
        int j=getIndex(input[ip]);
        if(i == -1 || j == -1)
        {
            printf("Invalid symbol\n");
            break;
        }
        char relation=precedence[i][j];
        if(relation == '<' || relation == '=')
        {
            stack[++top]=input[ip++];
            printf("Shift\n");
        }
        else if(relation == '>')
        {
            if(stack[top]=='i')
            {
                stack[top]='E';
                printf("Reduce by production: E -> id\n");
            }
            else if( top>=2 && stack[top]==')'&& stack[top-1]=='E' && stack[top-2]=='(')
            {
                top-=2;
                stack[top]='E';
                printf("Reduce by production: E -> (E)\n");
            }
            else if(top>=2&&stack[top]=='E'&&(stack[top-1]=='+'||stack[top-1]=='-'||stack[top-1] =='*'||stack[top-1]=='/')&&stack[top-2]=='E')
            {
                char op=stack[top-1];
                top-=2;
                stack[top] = 'E';   // reduce to E
                if (op == '+')
                    printf("Reduce by production: E -> E + E\n");
                else if (op == '-')
                    printf("Reduce by production: E -> E - E\n");
                else if (op == '*')
                    printf("Reduce by production: E -> E * E\n");
                else if (op == '/')
                    printf("Reduce by production: E -> E / E\n");
            }
            else
            {
                printf("Error invalid handle\n");
                break;
            }
        }
        else if (relation =='a')
        {
            if (stack[top] == 'E' && input[ip] == '$')
            {
                printf("ACCEPT\n");
                break;
            }
            else 
            {
                printf("ERROR: Invalid accept state\n");
                break;
            }
        }
        else
        {
            printf("ERROR: Invalid precedence\n");
            break;
        }
    }
    return 0;
}