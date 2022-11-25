#include <bits/stdc++.h>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void judge_exit(int sco, const char* rep) {
    printf("%d\n", sco);
    printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 100000 + 5;

int N, M;
int a[MAX_N], f[21][MAX_N], g[21][MAX_N];


int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    // fin = fopen("datax.in", "r");
    // fout = fopen("my-1.out", "r");
    if (!fin || !fout) {
        judge_exit(0, "file error");
    }

    fscanf(fin, "%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        if (fscanf(fout, "%d", &a[i]) != 1) {
            judge_exit(0, "read a[i] failed");
        }
        if (a[i] < 0 || a[i] > 1 << 20) {
            judge_exit(0, "a[i] out of range");
        }
        f[0][i] = g[0][i] = a[i];
    }
    if (fscanf(fout, "%s", buf) != -1) {
        judge_exit(0, "extra output");
    }
    for (int j = 1; 1 << j <= N; j ++) {
        for (int i = N - (1 << j) + 1, k = 1 << j - 1; i >= 1; i --) {
            f[j][i] = f[j - 1][i] | f[j - 1][i + k];
            g[j][i] = g[j - 1][i] & g[j - 1][i + k];
        }
    }
    for (int i = 1; i <= M; i ++) {
        int op, l, r, x, j, y;
        fscanf(fin, "%d%d%d%d", &op, &l, &r, &x);
        for (j = 0; 1 << j + 1 <= r - l + 1; j ++);
        if (op == 1) {
            y = f[j][l] | f[j][r - (1 << j) + 1];
        } else {
            y = g[j][l] & g[j][r - (1 << j) + 1];
        }
        if (x != y) {
            sprintf(buf, "req[%d]: op=%d,l=%d,r=%d,x=%d  error", i, op, l, r, x);
            judge_exit(0, buf);
        }
    }
    judge_exit(1, "ok");
    return 0;
}