#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_N 500005

int A, B, C, ans, cnt0[2], cnt[2], f[MAX_N];
char a[MAX_N], b[MAX_N], c[MAX_N];

void judge_exit(int score) {
    printf("%d\n", score);
    exit(0);
}

void solve() {
    A = strlen(a + 1);
    B = strlen(b + 1);
    f[1] = 0;
    for (int i = 2, j = 0; i <= B; i ++) {
        for (; j && b[i] != b[j + 1]; j = f[j]);
        j += b[i] == b[j + 1];
        f[i] = j;
    }
    for (int i = 1; i <= A; i ++) {
        cnt[a[i] - '0'] ++;
    }
    cnt0[0] = cnt[0];
    cnt0[1] = cnt[1];
    for (int i = 1, j = 0; i <= A; i ++) {
        if (cnt[b[j + 1] - '0']) {
            a[i] = b[j + 1];
            cnt[b[j + 1] - '0'] --;
            if (++ j == B) {
                ans ++;
                j = f[j];
            }
        } else {
            a[i] = b[j + 1] ^ 1;
            cnt[a[i] - '0'] --;
        }
    }
}

int main() {
    FILE *fi = fopen("INPUT.TXT", "r");
    fscanf(fi, "%s%s", a + 1, b + 1);
    fclose(fi);
    solve();

    FILE* fo = fopen("OUTPUT.TXT", "r");
    if (fscanf(fo, "%s", c + 1) != 1) {
        judge_exit(0);
    }
    C = strlen(c + 1);
    if (C != A) {
        judge_exit(0);
    }
    cnt[0] = cnt[1] = 0;
    for (int i = 1; i <= C; i ++) {
        if (c[i] < '0' || c[i] > '1') {
            judge_exit(0);
        }
        cnt[c[i] - '0'] ++;
    }
    if (cnt[0] != cnt0[0] || cnt[1] != cnt0[1]) {
        judge_exit(0);
    }
    for (int i = 1, j = 0; i <= C; i ++) {
        for (; j && c[i] != b[j + 1]; j = f[j]);
        j += c[i] == b[j + 1];
        if (j == B) {
            ans --;
            j = f[j];
        }
    }
    if (ans != 0) {
        judge_exit(0);
    }
    judge_exit(1);
    return 0;
}