#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(0x9610);
int pid;
char fn[100];

const int MAX_N = 1000000 + 5;

int N, M, P;
int a[MAX_N];

int main() {
    N = 1e6;
    M = 2e5;
    P = 1e4;
    P -= Rand() % (P / 10);
    long long Al = -1e9;
    long long Ar = 1e9;

    FILE *f = fopen("data/2.in", "w");
    fprintf(f, "%d %d %d\n", N, M, P);
    for (int i = 1; i <= N; i ++) {
        a[i] = Rand() % (Ar - Al + 1) + Al;
        if (i == N * 0.25) {
            Al = P, Ar = 1e9;
        } else if (i == N * 0.50) {
            Al = -1e9, Ar = 0;
        } else if (i == N * 0.75) {
            Al = -1e9, Ar = -P;
        }
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= M; i ++) {
        int l, r;
        l = Rand() % N + 1;
        r = Rand() % N + 1;
        if (l > r) {
            swap(l, r);
        }
        fprintf(f, "%d %d\n", l, r);
    }
    fclose(f);
    return 0;
}