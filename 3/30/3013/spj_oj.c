#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_N 2000005

int N, A, B;
int s[MAX_N], a[MAX_N], b[MAX_N];
char ans[MAX_N];

int main() {
    FILE *fi = fopen("INPUT.TXT", "r");
    fscanf(fi, "%d", &N);
    for (int i = 1; i <= N; i ++) {
        fscanf(fi, "%d", &s[i]);
    }
    fclose(fi);

    FILE *fo = fopen("OUTPUT.TXT", "r");
    fscanf(fo, "%s", ans + 1);
    fclose(fo);

    if (strlen(ans + 1) != N) {
        printf("0\n");
        fprintf(stderr, "length error\n");
        exit(0);
    }
    for (int i = 1; i <= N; i ++) {
        if (ans[i] == '0') {
            a[++ A] = s[i];
        } else {
            b[++ B] = s[i];
        }
    }
    if (A != B) {
        printf("0\n");
        fprintf(stderr, "cnt0 != cnt1\n");
        exit(0);
    }
    for (int i = 1; i <= A; i ++) {
        if (a[i] != b[i]) {
            printf("0\n");
            fprintf(stderr, "a != b: i=%d\n", i);
            exit(0);
        }
    }
    printf("1\n");
    return 0;
}