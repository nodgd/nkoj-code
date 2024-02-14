#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(10877);
int pid;
char fn[1000];

const int MAX_N = 100000 + 5;

void gen_one(int N, int A, string Ty = "") {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    
    int M = N;
    if (N <= 50000) {
        (Rand() & 1 ? N : M) -= Rand() % 10; 
    }
    static int a[MAX_N], p[MAX_N];
    static pair<int,int> e[MAX_N];
    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        a[i] = Rand() % A + 1;
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
        p[i] = i;
    }
    for (int i = 2; i <= N; i ++) {
        int j = i >> 1;
        if (i > N * 0.25) j = i - 1;
        if (i > N * 0.50) j = i - 1 - Rand() % 8;
        if (i > N * 0.75) j = N * 0.5 + Rand() % 8;
        e[i - 1] = make_pair(i, j);
    }
    shuffle(p + 1, p + 1 + N, Rand);
    shuffle(e + 1, e + N, Rand);
    for (int i = 1; i < N; i ++) {
        int x = e[i].first, y = e[i].second;
        if (Rand() & 1) swap(x, y);
        fprintf(f, "%d %d\n", p[x], p[y]);
    }
    fprintf(f, "%d\n", M);
    for (int i = 1; i <= M; i ++) {
        int op = Rand() % 2;
        int u, v, w;
        do {
            u = Rand() % N + 1;
            v = Rand() % N + 1;
        } while (u == v);
        w = Rand() % A + 1;
        if (op == 0) {
            fprintf(f, "Q %d %d\n", u, v);
        } else {
            fprintf(f, "C %d %d\n", u, w);
        }
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(5000, 20);
    gen_one(30000, 3);
    gen_one(70000, 5);
    gen_one(100000, 20, "line");
    gen_one(70000, 10);
    gen_one(100000, 20);
    return 0;
}
