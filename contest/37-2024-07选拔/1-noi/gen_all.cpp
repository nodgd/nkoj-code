#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x0725D11);
int pid;
char fn[1000];

void gen_one() {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int N, M, Q, S;
    N = M = Q = S = 1e5;
    if (pid == 1) N = M = Q = S = 5000;
    if (pid == 2) S = 50;

    fprintf(f, "%d %d\n", N, M);
    set<pair<int,int>> sp;
    set<int> ss;
    for (int i = 1; i <= M; i ++) {
        int r, c, s;
        do {
            r = Rand() % N + 1;
            c = Rand() % N + 1;
        } while (sp.count(make_pair(r, c)));
        sp.insert(make_pair(r, c));
        s = Rand() % S + 1;
        while (S >= M && ss.count(s)) {
            s = Rand() % S + 1;
        }
        ss.insert(s);
        fprintf(f, "%d %d %d\n", r, c, s);
    }
    fprintf(f, "%d\n", Q);
    int t_ = N / 3 + Rand() % (N / 3);
    for (int i = 1; i <= Q; i ++) {
        int x, y, t, k;
        t = Rand() % N + 1;
        if (pid == 4) t = t_;
        x = Rand() % (N - t + 1) + 1;
        y = Rand() % (N - t + 1) + 1;
        long long u = t * (t + 1ll) >> 1;
        long long v = 1ll * N * N;
        int m = ceil((M * u * (Rand() % 7 ? 0.8 : 1.6)) / v);
        k = Rand() % m + 1;
        if (pid == 3) k = 1;
        fprintf(f, "%d %d %d %d\n", x, y, t, k);
    }
    fclose(f);
    sprintf(fn, "my-1.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one();
    gen_one();
    gen_one();
    gen_one();
    gen_one();
    return 0;
}