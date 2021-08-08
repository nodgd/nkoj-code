#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void judge_exit(int sco) {
    printf("%d\n", sco);
    exit(0);
}

const int MAX_L = 250000 + 5;
int N, Ans;
char A[1 << 8 | 5];
int L, x[MAX_L], y[MAX_L];
int M, b[MAX_L], K, c[MAX_L];

int solve() {
    if (A[0] == '0') return 0;
    for (int s = 1; s < 1 << N; s ++) {
        if (A[s] == '0') continue;
        for (int t = s - 1 & s; t != s; t = t - 1 & s) {
            if (A[t] == '0') return 0;
        }
    }
    return 1;
}
int main() {
    fin = fopen("input.txt", "r");
    fscanf(fin, "%d%s", &N, A);
    Ans = solve();
    fout = fopen("output.txt", "r");
    if (fscanf(fout, "%s", buf) != 1) judge_exit(0);
    if (Ans == 0 && strcmp(buf, "Impossible")) judge_exit(0);
    if (Ans == 1 && strcmp(buf, "Possible")) judge_exit(0);
    if (Ans == 0) judge_exit(1);
    if (fscanf(fout, "%d", &L) != 1) judge_exit(0);
    if (L < 0 || L > 250000) judge_exit(0);
    for (int i = 0; i <= L; i ++) {
        if (fscanf(fout, "%d%d", &x[i], &y[i]) != 2) judge_exit(0);
        if (x[i] < 0 || x[i] > N || y[i] < 0 || y[i] > 1) judge_exit(0);
        if (i && abs(x[i] - x[i - 1]) + abs(y[i] - y[i - 1]) > 1) judge_exit(0);
    }
    if (fscanf(fout, "%s", buf) == 1) judge_exit(0);
    if (x[0] != x[L] || y[0] != y[L]) judge_exit(0);
    for (int i = 1; i <= L; i ++) {
        if (y[i - 1] == y[i]) {
            b[M ++] = (x[i - 1] < x[i] ? x[i - 1] : x[i]) << 1 | y[i];
        }
    }
    for (int s = 0; s < 1 << N; s ++) {
        for (int i = K = 0; i < M; i ++) {
            if (s >> (b[i] >> 1) & 1) {
                if (K && c[K] == b[i]) K --;
                else c[++ K] = b[i];
            }
        }
        if (A[s] != (K ? '0' : '1')) judge_exit(0);
    }
    judge_exit(1);
    return 0;
}