#include <stdio.h> 
#include <string.h> 
 
int main() { 
    char tac[10][30], result[10], op1[10], op2[10], op; 
    int n; 
 
    printf("Enter number of three-address statements: "); 
    scanf("%d", &n); 
    getchar(); // to consume newline 
 
    printf("\nEnter the three-address statements one per line:\n"); 
    for (int i = 0; i < n; i++) { 
        fgets(tac[i], sizeof(tac[i]), stdin); 
        tac[i][strcspn(tac[i], "\n")] = '\0'; // remove newline 
    } 
 
    printf("\nEquivalent 8086 Assembly Code:\n"); 
 
    for (int i = 0; i < n; i++) { 
        // Check if it's assignment or arithmetic 
        if (sscanf(tac[i], "%s = %s %c %s", result, op1, &op, op2) == 4) { 
            switch (op) { 
                case '+': 
                    printf("MOV AX, %s\n", op1); 
                    printf("ADD AX, %s\n", op2); 
                    printf("MOV %s, AX\n\n", result); 
                    break; 
 
                case '-': 
                    printf("MOV AX, %s\n", op1); 
                    printf("SUB AX, %s\n", op2); 
                    printf("MOV %s, AX\n\n", result); 
                    break; 
 
                case '*': 
                    printf("MOV AX, %s\n", op1); 
                    printf("MOV BX, %s\n", op2); 
                    printf("MUL BX\n"); 
                    printf("MOV %s, AX\n\n", result); 
                    break; 
 
                case '/': 
                    printf("MOV AX, %s\n", op1); 
                    printf("MOV BX, %s\n", op2); 
                    printf("DIV BX\n"); 
                    printf("MOV %s, AX\n\n", result); 
                    break; 
            } 
        } else if (sscanf(tac[i], "%s = %s", result, op1) == 2) { 
            printf("MOV AX, %s\n", op1); 
            printf("MOV %s, AX\n\n", result); 
        } 
    } 
 
    return 0; 
}