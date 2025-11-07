#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int nfa[20][10][20],nfa_states, nfa_symbols;
char symbols[10];
int dfa[100][10],dfa_states = 0,visited[100] = {0};
int dfa_state_sets[100][20];
int dfa_set_size[100];
int is_equal(int *a, int *b, int len) {
    for (int i = 0; i < len; i++) {
        if (a[i] != b[i]) return 0;
    }
    return 1;
}
int state_set_exists(int *set, int size) {
    for (int i = 0; i < dfa_states; i++) {
        if (dfa_set_size[i] != size) continue;
        if (is_equal(dfa_state_sets[i], set, size)) return i;
    }
    return -1;
}
void sort(int *a, int n) {
    for (int i = 0; i < n-1; i++)
        for (int j = i+1; j < n; j++)
            if (a[i] > a[j]) {
                int t = a[i]; a[i] = a[j]; a[j] = t;
            }
}
void add_dfa_state(int *set, int size) {
    sort(set, size);
    int index = state_set_exists(set, size);
    if (index == -1) {
        memcpy(dfa_state_sets[dfa_states], set, sizeof(int) * size);
        dfa_set_size[dfa_states] = size;
        dfa_states++;
    }
}
void nfa2dfa() {
    int temp_set[20], temp_size;
    add_dfa_state((int[]){0}, 1);
    for (int i = 0; i < dfa_states; i++) {
        for (int s = 0; s < nfa_symbols; s++) {
            temp_size = 0;
            for (int j = 0; j < dfa_set_size[i]; j++) {
                int nfa_state = dfa_state_sets[i][j];
                for (int k = 0; k < nfa_states; k++) {
                    if (nfa[nfa_state][s][k]) {
                        int exists = 0;
                        for (int t = 0; t < temp_size; t++) {
                            if (temp_set[t] == k) {
                                exists = 1;
                                break;
                            }
                        }
                        if (!exists) {
                            temp_set[temp_size++] = k;
                        }
                    }
                }
            }
            add_dfa_state(temp_set, temp_size);
            int dest_index = state_set_exists(temp_set, temp_size);
            dfa[i][s] = dest_index;
        }
    }
}
void print_dfa() {
    printf("\nDFA Transition Table:\n");
    printf("State\t");
    for (int i = 0; i < nfa_symbols; i++) {
        printf("%c\t", symbols[i]);
    }
    printf("\n");

    for (int i = 0; i < dfa_states; i++) {
        printf("{");
        for (int j = 0; j < dfa_set_size[i]; j++) {
            printf("%d", dfa_state_sets[i][j]);
            if (j != dfa_set_size[i]-1) printf(",");
        }
        printf("}\t");

        for (int j = 0; j < nfa_symbols; j++) {
            int dest = dfa[i][j];
            printf("{");
            for (int k = 0; k < dfa_set_size[dest]; k++) {
                printf("%d", dfa_state_sets[dest][k]);
                if (k != dfa_set_size[dest]-1) printf(",");
            }
            printf("}\t");
        }
        printf("\n");
    }
}
int main() {
    int transitions;
    printf("Enter number of NFA states: ");
    scanf("%d", &nfa_states);

    printf("Enter number of input symbols: ");
    scanf("%d", &nfa_symbols);

    printf("Enter input symbols: ");
    for (int i = 0; i < nfa_symbols; i++) {
        scanf(" %c", &symbols[i]);
    }
    printf("Enter transitions:\n");
    while (1) {
        int from, to;
        char symbol;
        scanf("%d %c %d", &from, &symbol, &to);
        if (from == -1 || to == -1) break;
        int symbol_index = -1;
        for (int i = 0; i < nfa_symbols; i++) {
            if (symbols[i] == symbol) {
                symbol_index = i;
                break;
            }
        }
        if (symbol_index != -1)
            nfa[from][symbol_index][to] = 1;
    }
nfa2dfa();
print_dfa();

    return 0;
}

