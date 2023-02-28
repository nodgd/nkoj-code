#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x10212);
int pid;
char fn[1000];

const int MAX_N = 4000 + 5;
const int P = 998244353;

int N, M;
int w[MAX_N], p[MAX_N];
bitset<MAX_N> e[MAX_N];


void gen_write() {
    sprintf(fn, "data/%d.in", ++ pid);
    fprintf(stderr, "%s\n", fn);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        assert(1 <= w[i] && w[i] < P);
        fprintf(f, "%d%c", w[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        p[i] = i;
    }
    shuffle(p + 1, p + 1 + N, Rand);
    int M_ = 0;
    for (int i = 1; i <= N; i ++) {
        for (int j = i + 1; j <= N; j ++) {
            if (e[i][j]) {
                fprintf(f, "%d %d\n", p[i], p[j]);
                M_ ++;
            }
        }
    }
    fclose(f);
    assert(M == M_);

    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}
void gen_rand(int N_, int M_) {
    N = N_, M = M_;
    M = min(M, N * (N - 1) / 2);
    for (int i = 1; i <= N; i ++) {
        w[i] = Rand() % (P - 1) + 1;
        e[i].reset();
    }
    for (int i = 1; i <= M; i ++) {
        int x, y;
        do {
            x = Rand() % N + 1;
            y = Rand() % N + 1;
        } while (x >= y || e[x][y]);
        e[x][y] = 1;
    }
    gen_write();
}
void gen_level(int N_, int M_, int K) {
    N = N_;
    for (int i = 1; i <= N; i ++) {
        w[i] = Rand() % (P - 1) + 1;
        e[i].reset();
    }
    static int n[MAX_N], sn[MAX_N], sm[MAX_N];
    for (int i = 1; i <= K; i ++) {
        n[i] = N / K;
    }
    for (int i = 1; i <= N % K; i ++) {
        int j = Rand() % K + 1;
        n[j] ++;
    }
    for (int i = 1; i <= K; i ++) {
        sn[i] = sn[i - 1] + n[i];
        sm[i] = sm[i - 1] + n[i] * n[i + 1];
    }
    M = min(M_, sm[K - 1]);
    for (int i = 1; i <= M; i ++) {
        int j, k, x, y;
        do {
            j = Rand() % sm[K - 1] + 1;
            k = lower_bound(sm + 1, sm + K, j) - sm;
            x = Rand() % n[k] + 1;
            x += sn[k - 1];
            y = Rand() % n[k + 1] + 1;
            y += sn[k];
        } while (e[x][y]);
        e[x][y] = 1;
    }
    gen_write();
}

int main() {
    gen_rand(20, 20);
    gen_rand(20, 20);
    gen_rand(89, 4000);
    gen_rand(90, 4000);
    gen_rand(300, 4000);
    gen_rand(1000, 4000);
    gen_rand(4000, 4000);
    gen_rand(2, 1);
    gen_rand(3, 3);
    gen_rand(4000, 1);
    gen_rand(4000, 10);

    gen_level(40, 200, 2);
    gen_level(40, 400, 2);
    gen_level(400, 4000, 2);
    gen_level(4000, 4000, 2);
    gen_level(4000, 4000, 10);
    gen_level(4000, 4000, 100);
    gen_level(4000, 4000, 800);
    gen_level(4000, 4000, 2000);
    gen_level(4000, 4000, 4000);
    return 0;
}