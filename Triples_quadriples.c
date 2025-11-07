#include <stdio.h>
#include <string.h>
#define MAX 20

struct TAC {
    char result[10], arg1[10], arg2[10], op[5];
};

int main() {
    struct TAC tac[MAX];
    int n, i;

    printf("Enter number of three address statements: ");
    scanf("%d", &n);

    printf("\nEnter TAC:\n");
    for (i = 0; i < n; i++) {
       
        scanf("%s = %s %s %s", tac[i].result, tac[i].arg1, tac[i].op, tac[i].arg2);
    }

    printf("\nQuadruple Representation:\n");
    printf("Op\tArg1\tArg2\tResult\n");
    for (i = 0; i < n; i++) {
        printf("%s\t%s\t%s\t%s\n", tac[i].op, tac[i].arg1, tac[i].arg2, tac[i].result);
    }

    printf("\nTriple Representation:\n");
    printf("Index\tOp\tArg1\tArg2\n");
    for (i = 0; i < n; i++) {
        char arg1[10], arg2[10];
        strcpy(arg1, tac[i].arg1);
        strcpy(arg2, tac[i].arg2);

        if (arg1[0] == 't')
            sprintf(arg1, "(%d)", arg1[1] - '1');
        if (arg2[0] == 't')
            sprintf(arg2, "(%d)", arg2[1] - '1');

        printf("%d\t%s\t%s\t%s\n", i, tac[i].op, arg1, arg2);
    }

    return 0;
}