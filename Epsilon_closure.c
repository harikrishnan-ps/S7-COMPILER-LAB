#include <stdio.h>
#include <string.h>
#define MAX 20
int e[MAX][MAX];   
int vis[MAX];
int states;
void dfs(int state) {
    vis[state] = 1;
    for (int i = 0; i < states; i++) {
        if (e[state][i] && !vis[i])
            dfs(i);
    }
}
int main() {
    int i, j, n;
    printf("Enter number of states in NFA: ");
    scanf("%d", &states);
    memset(e, 0, sizeof(e));
    printf("Enter number of epsilon transitions: ");
    scanf("%d", &n);
    printf("Enter transitions:\n");
    for (i = 0; i < n; i++) {
        int from, to;
        scanf("%d %d", &from, &to);
        e[from][to] = 1;
    } 
    for (i = 0; i < states; i++) {
        memset(vis, 0, sizeof(vis));
        dfs(i);
        printf("E-closure(%d): ", i);
        for (j = 0; j < states; j++) {
            if (vis[j])
                printf("%d ", j);
        }
        printf("\n");
    }
    return 0;
}