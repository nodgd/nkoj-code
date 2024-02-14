#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(9199);
int pid;
char fn[1000];

const int MAX_N = 100000 + 5;
const int MAX_M = 600000 + 5;

int N, M, Q;
int ver[MAX_N], p[MAX_N];
struct Edge {
    int u, v, w;
} e[MAX_M];

void gen_one(int N_, int M_, int Q_) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_, M = M_, Q = Q_;
    for (int i = 1; i <= N; i ++)  {
        ver[i] = Rand() & 1;
        p[i] = i;
    }
    shuffle(p + 1, p + 1 + N, Rand);
    for (int i = 1; i <= M; i ++) {
        int u, v, w;
        if (i <= M * 0.3 || i > M * 0.8 || Rand() % 5 == 0) {
            do {
                u = Rand() % N + 1;
                v = Rand() % N + 1;
            } while (u == v);
            w = ver[u] ^ ver[v];
        } else {
            int k = Rand() % 40 + 11;
            do {
                u = p[Rand() % min(N, k) + 1];
                v = p[Rand() % min(N, k) + 1];
            } while (u == v);
            ver[v] ^= 1;
            w = ver[u] ^ ver[v];
        }
        e[i] = (Edge){u, v, w};
    }
    fprintf(f, "%d %d %d\n", N, M, Q);
    for (int i = 1; i <= M; i ++) {
        int x = Rand() & 1;
        fprintf(f, "%d %d %d %d\n", e[i].u, x, e[i].v, x ^ e[i].w);
    }
    for (int i = 1; i <= Q; i ++) {
        int l = Rand() % M + 1;
        int r = Rand() % M + 1;
        if (l > r) swap(l, r);
        fprintf(f, "%d %d\n", l, r);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(30, 100, 300);

    gen_one(300, 1000, 1000);

    gen_one(10000, 50000, 1e6);
    
    gen_one(100000, 600000, 1e6);

    return 0;
}