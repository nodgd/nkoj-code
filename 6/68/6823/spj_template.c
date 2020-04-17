#ifndef ANS
const int ans[][6] = {};
#endif

#include <stdio.h>
#include <stdlib.h>

int N, M, P;
int n, b[10];

void judge_exit(int s) {
    printf("%d\n", s);
    exit(0);
}

int main() {
    FILE* fin = fopen("INPUT.TXT", "r");
    FILE* fout = fopen("OUTPUT.TXT", "r");
    fscanf(fin, "%d%d%d", &N, &M, &P);
    int n_max = 100 / P;
    for (int i = 1, x; i <= N; i ++) {
        fscanf(fin, "%d", &x);
    }
    for (int i = 1, q = 0; i <= M; i ++) {
        int op, l, r, x;
        fscanf(fin, "%d%d%d", &op, &l, &r);
        if (op == 1) {
            fscanf(fin, "%d", &x);
        } else if (op == 2) {
        } else {
            int nn = ans[q][0];
            if (fscanf(fout, "%d", &n) != 1 || n < nn || n > n_max) {
                judge_exit(0);
            }
            for (int j = 1; j <= n; j ++) {
                if (fscanf(fout, "%d", &b[j]) != 1 || b[j] < 1) {
                    judge_exit(0);
                }
            }
            for (int j = 2, k; j <= n; j ++) {
                int t = b[j];
                for (k = j - 1; k >= 1 && b[k] > t; k --) {
                    b[k + 1] = b[k];
                }
                b[k + 1] = t;
            }
            for (int j = 1, k = 1; k <= nn; k ++) {
                int t = ans[q][k];
                for (; j <= n && b[j] < t; j ++);
                if (b[j] != t) {
                    judge_exit(0);
                }
            }
            q ++;
        }
    }
    judge_exit(1);
    return 0;
}