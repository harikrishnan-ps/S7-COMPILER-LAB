#include <stdio.h> 
#include <string.h> 
#include <ctype.h> 
#include <stdlib.h> 
struct Expression { 
    char lhs[10], rhs[20]; 
}; 
int evaluate(char *expr) { 
    int a, b; 
    char op; 
    if (sscanf(expr, "%d%c%d", &a, &op, &b) == 3) { 
        switch (op) { 
            case '+': return a + b; 
            case '-': return a - b; 
            case '*': return a * b; 
            case '/': return b != 0 ? a / b : 0; 
        } 
    } 
    return atoi(expr); 
} 
int main() { 
    int n, i, j; 
    struct Expression expr[10]; 
    char var[10][10], val[10][10]; 
    int constCount = 0; 
    printf("Enter number of statements: "); 
    scanf("%d", &n); 
    printf("Enter statements:\n"); 
    for (i = 0; i < n; i++)  
        scanf("%s = %s", expr[i].lhs,expr[i].rhs); 
    for (i = 0; i < n; i++) { 
        int isConst = 1; 
        for (j = 0; expr[i].rhs[j] != '\0'; j++) { 
            if (!isdigit(expr[i].rhs[j])) { 
                isConst = 0; 
                break; 
            } 
        } 
        if (isConst) { 
            strcpy(var[constCount], expr[i].lhs); 
            strcpy(val[constCount], expr[i].rhs); 
            constCount++; 
        } 
    } 
    for (i = 0; i < n; i++) { 
        j=0; 
        while(j < constCount) { 
           if (strstr(expr[i].rhs, var[j]) != NULL) { 
                char temp[50] = ""; 
                for (int k = 0; expr[i].rhs[k] != '\0'; k++) { 
                    if (strncmp(&expr[i].rhs[k], var[j], strlen(var[j])) == 0) { 
                        strcat(temp, val[j]); 
                        k += strlen(var[j]) - 1; 
                    } else { 
                        strncat(temp, &expr[i].rhs[k], 1); 
                    } 
 
                } 
                strcpy(expr[i].rhs, temp); 
            } 
            j++; 
        } 
        int hasOp = 0; 
        for (int k = 0; expr[i].rhs[k] != '\0'; k++) { 
            if (expr[i].rhs[k] == '+' || expr[i].rhs[k] == '-' || 
                expr[i].rhs[k] == '*' || expr[i].rhs[k] == '/') { 
                hasOp = 1; 
                break; 
            } 
        } 
        if (hasOp) { 
            int res = evaluate(expr[i].rhs); 
            char temp[20]; 
            sprintf(temp, "%d", res); 
            strcpy(expr[i].rhs, temp); 
            strcpy(var[constCount], expr[i].lhs); 
            strcpy(val[constCount], temp); 
            constCount++; 
            i=-1; 
        } 
    } 
    printf("\nAfter Constant Propagation:\n"); 
    for (i = 0; i < n; i++) { 
        printf("%s = %s\n", expr[i].lhs, expr[i].rhs); 
    } 
    return 0; 
} 