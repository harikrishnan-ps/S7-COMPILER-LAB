#include <stdio.h>
#include <string.h>
#include <ctype.h>

int tempCount = 1;

void newTemp(char *temp){
    sprintf(temp, "t%d", tempCount++);
}


int precedence(char op){
    if (op == '*' || op == '/')
        return 2;
    if (op == '+' || op == '-')
        return 1;
    return 0;
}

void generateTAC(char exp[]) {
    char stack[100], post[100];
    int top = -1, k = 0;
    for (int i = 0; exp[i]; i++) {
        char c = exp[i];

        if (isalnum(c)) {
            post[k++] = c;
        }
        else if (c == '(') {
            stack[++top] = c;
        }
        else if (c == ')') {
            while (top != -1 && stack[top] != '(') {
                post[k++] = stack[top--];
            }
            top--;
        } 
        else {
            while (top != -1 && precedence(stack[top]) >= precedence(c)) {
                post[k++] = stack[top--];
            }
            stack[++top] = c;
        }
    }
    while (top != -1) {
        post[k++] = stack[top--];
    }
    post[k] = '\0';
    char tacStack[100][10];
    int tacTop = -1;
    int idx=0;
    for (int i = 0; i < k; i++) {
        char c = post[i];
        if (isalnum(c)) {
            char operand[2] = {c, '\0'};
            strcpy(tacStack[++tacTop], operand);
        }
        else {
            char op2[10], op1[10], result[10];
            strcpy(op2, tacStack[tacTop--]);
            strcpy(op1, tacStack[tacTop--]);
            newTemp(result);
            printf("%s = %s %c %s\n", result, op1, c, op2);
            strcpy(tacStack[++tacTop], result);
        }
    }
}

int main(){
    char exp[100];
    printf("Enter an expression: ");
    scanf("%s", exp);

    printf("\nThree Address Code:\n");
    generateTAC(exp);
    return 0;
}