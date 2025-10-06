#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(12185);
int pid;
char fn[1000];

const int MAX_N = 150000 + 5;

void gen_one(int N) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *fin = fopen(fn, "w");

    int M = N, D = 0;
    static int f[MAX_N], d[MAX_N];
    for (int i = 2; i <= N; i ++) {
        int j = i >> 1;
        if (i > N * 0.2) j = i - 1;
        if (i > N * 0.4) j = i - 1 - Rand() % 10;
        if (i > N * 0.6) j = Rand() % 100 ? i - 1 : 1;
        if (i > N * 0.8) j = Rand() % (i - 1) + 1;
        j = max(min(j, i - 1), 1);
        f[i] = j;
        d[i] = d[j] + 1;
        D = max(D, d[i]);
    }
    int K = Rand() % (D / 4) + D / 4;

    fprintf(fin, "%d %d %d\n", N, M, K);
    static pair<int,int> e[MAX_N];
    static int p[MAX_N];
    for (int i = 2; i <= N; i ++) e[i - 1] = make_pair(i, f[i]);
    for (int i = 1; i <= N; i ++) p[i] = i;
    shuffle(p + 1, p + 1 + N, Rand);
    shuffle(e + 1, e + N, Rand);
    for (int i = 1; i < N; i ++) {
        int x = e[i].first, y = e[i].second;
        if (Rand() % 2) swap(x, y);
        fprintf(fin, "%d %d\n", p[x], p[y]);
    }
    set<pair<int,int>> ps;
    for (int i = 1; i <= M; i ++) {
        int x, y;
        do {
            x = Rand() % N + 1;
            y = Rand() % N + 1;
            if (x > y) swap(x, y);
        } while (x == y || ps.count(make_pair(x, y)));
        ps.insert(make_pair(x, y));
        if (Rand() & 1) swap(x, y);
        fprintf(fin, "%d %d\n", x, y);
    }
    fclose(fin);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(5e4);
    gen_one(10e4);
    gen_one(15e4);
}