#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0xCF1479D);
int pid;
char fn[1000];

const int MAX_N = 300000 + 5;

void gen_one(int N) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *fin = fopen(fn, "w");

    int Q = N;
    fprintf(fin, "%d %d\n", N, Q);
    static int a[MAX_N];
    for (int i = 1; i <= N; i ++) {
        a[i] = Rand() % N + 1;
        if (i > 100 && Rand() % 10) {
            a[i] = a[Rand() % 100 + 1];
        }
        fprintf(fin, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    
    static pair<int,int> e[MAX_N];
    for (int i = 2, j; i <= N; i ++) {
        if (pid == 1) j = Rand() % (i - 1) + 1;
        if (pid == 2) j = i - 1 - Rand() % 10, j = max(j, 1);
        if (pid == 3) j = Rand() % 100 ? i - 1 : 1;
        if (pid == 4) j = i % 200 == 1 ? Rand() % (i - 1) + 1 : i - 1;
        e[i - 1] = make_pair(i, j);
    }
    static int p[MAX_N];
    for (int i = 1; i <= N; i ++) p[i] = i;
    shuffle(p + 1, p + 1 + N, Rand);
    shuffle(e + 1, e + N, Rand);
    for (int i = 1; i < N; i ++) {
        int x = e[i].first, y = e[i].second;
        if (Rand() & 1) swap(x, y);
        fprintf(fin, "%d %d\n", p[x], p[y]);
    }

    for (int i = 1; i <= Q; i ++) {
        int u, v, l, r;
        u = Rand() % N + 1;
        v = Rand() % N + 1;
        l = Rand() % N + 1;
        r = Rand() % N + 1;
        if (l > r) swap(l, r);
        fprintf(fin, "%d %d %d %d\n", u, v, l, r);
    }
    fclose(fin);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(3e5);
    gen_one(3e5);
    gen_one(3e5);
    gen_one(3e5);
}