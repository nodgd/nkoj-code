#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(10566);
int sid, pid;
char fn[10000];

const int MAX_N = 200000 + 5;

int N, Q, a[MAX_N], p[MAX_N];

void gen_one(int N_, int Q_) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_, Q = Q_;
    int A = 1e9;
    int D = sid == 1 ? 1000 : 2e5;
    for (int i = 1; i <= N; i ++) {
        a[i] = Rand() % A + 1;
        
    }
    for (int i = 1; i <= N; i ++) {
        p[i] = Rand() % N + 1;
        if (i <= N / 3) {
            if (Rand() % (N / 4)) p[i] = i + 1;
        }
        if (sid == 3) {
            p[i] = min(i + 1, N);
        }
    }

    fprintf(f, "%d %d\n", N, Q);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", p[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= Q; i ++) {
        int g = Rand() % N + 1;
        int d = Rand() % D + 1;
        fprintf(f, "%d %d\n", g, d);
    }

    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(1e3, 2e5);

    sid = 2, pid = 0;
    gen_one(1e3, 1e3);

    sid = 3, pid = 0;
    gen_one(2e5, 2e5);

    sid = 4, pid = 0;
    gen_one(7e4, 7e4);
    
    sid = 5, pid = 0;
    gen_one(2e5, 2e5);

    return 0;
}