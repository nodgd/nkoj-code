#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(9204);
int pid;
char fn[100];

int N, M, K;
int b[200000 + 5];

void gen1(int t) {
    sprintf(fn, "%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int N_ = 1e9;
    do {
        N = Rand() % (N_ - 1) + 2;
    } while (N < t * 2);
    fprintf(stderr, "pid=%d, t=%d\n", pid, t);
    K = 1e9;
    K = Rand() % K + 1;
    int B = N / 2 / t;
    M = min(N / 2 / t, 200000);
    M = Rand() % M + 1;
    set<int> bs;
    for (int i = 1; i <= M; i ++) {
        do {
            b[i] = (Rand() % B + 1) * t;
        } while (bs.count(b[i]));
        bs.insert(b[i]);
    }
    sort(b + 1, b + 1 + M);

    fprintf(f, "%d %d %d\n", N, M, K);
    for (int i = 1; i <= M; i ++) {
        fprintf(f, "%d%c", b[i], i < M ? ' ' : '\n');
    }
    fclose(f);
}

int main() {
    gen1(1);
    gen1(23);
    gen1(456);
    gen1(78);
    gen1(9);
    for (int i = 6; i <= 11; i ++) {
        int k = Rand() % 20 + 4, x = 1;
        for (int j = 1; j <= k; j ++) {
            x = x << 1 | Rand() & 1;
        }
        gen1(x);
    }
    return 0;
}