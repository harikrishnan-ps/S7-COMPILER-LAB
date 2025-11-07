#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define max 20
#define size 20

char pro[max][size];
int np;

char firs[max][size], flw[max][size];

int ntr(char c) { return (c >= 'A' && c <= 'Z'); }

void add(char set[], char c) {
    if (c == '\0') return;
    if (!strchr(set, c)) {
        int l = strlen(set);
        set[l] = c;
        set[l+1] = '\0';
    }
}

void fir() {
    int chg = 1;
    while (chg) {
        chg = 0;
        for (int i = 0; i < np; i++) {
            char l = pro[i][0];
            char *r = pro[i] + 2;
            for (int k = 0; r[k] != '\0'; k++) {
                if (!ntr(r[k])) {
                    if (!strchr(firs[l-'A'], r[k])) {
                        add(firs[l-'A'], r[k]);
                        chg = 1;
                    }
                    break;
                } else {
                    for (int m = 0; firs[r[k]-'A'][m] != '\0'; m++) {
                        if (firs[r[k]-'A'][m] != '#') {
                            if (!strchr(firs[l-'A'], firs[r[k]-'A'][m])) {
                                add(firs[l-'A'], firs[r[k]-'A'][m]);
                                chg = 1;
                            }
                        }
                    }
                    if (!strchr(firs[r[k]-'A'], '#')) break;
                }
            }
        }
    }
}

void folw() {
    flw[pro[0][0]-'A'][0] = '$';
    int chg = 1;
    while (chg) {
        chg = 0;
        for (int i = 0; i < np; i++) {
            char l = pro[i][0];
            char *r = pro[i] + 2;
            for (int k = 0; r[k] != '\0'; k++) {
                if (ntr(r[k])) {
                    char *sb = flw[r[k]-'A'];
                    if (r[k+1] != '\0') {
                        if (ntr(r[k+1])) {
                            for (int m = 0; firs[r[k+1]-'A'][m] != '\0'; m++) {
                                if (firs[r[k+1]-'A'][m] != '#') {
                                    if (!strchr(sb, firs[r[k+1]-'A'][m])) {
                                        add(sb, firs[r[k+1]-'A'][m]);
                                        chg = 1;
                                    }
                                }
                            }
                        } else {
                            if (!strchr(sb, r[k+1])) {
                                add(sb, r[k+1]);
                                chg = 1;
                            }
                        }
                    }
                    if (r[k+1] == '\0' || (ntr(r[k+1]) && strchr(firs[r[k+1]-'A'], '#'))) {
                        for (int m = 0; flw[l-'A'][m] != '\0'; m++) {
                            if (!strchr(sb, flw[l-'A'][m])) {
                                add(sb, flw[l-'A'][m]);
                                chg = 1;
                            }
                        }
                    }
                }
            }
        }
    }
}

int main() {
    printf("Enter number of productions: ");
    scanf("%d", &np);

    printf("Enter production (A>XYz,# for epsilon):\n");
    for (int i = 0; i < np; i++) {
        scanf("%s", pro[i]);
    }

    fir();
    folw();

    printf("\nFIRST sets:\n");
    for (int i = 0; i < np; i++) {
        char l = pro[i][0];
        printf("FIRST(%c) = { %s }\n", l, firs[l-'A']);
    }

    printf("\nFOLLOW sets:\n");
    for (int i = 0; i < np; i++) {
        char l = pro[i][0];
        printf("FOLLOW(%c) = { %s }\n", l, flw[l-'A']);
    }

    return 0;
}
