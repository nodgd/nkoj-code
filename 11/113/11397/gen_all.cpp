#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11397);
int pid;
char fn[1000];

const int MAX_N = 1000000 + 5;

void gen_one(int N, int Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int Q = N;

    static int a[MAX_N];
    if (Ty == 1) {
        for (int i = 1; i <= N; i ++) a[i] = i;
        shuffle(a + 1, a + 1 + N, Rand);
    } else {
        for (int i = 1; i <= N; i ++) {
            a[i] = Rand() % N + 1;
        }
    }

    static int p[MAX_N], b[MAX_N];
    int n = N / 10;
    for (int i = 1; i <= 10; i ++) {
        for (int j = 1; j <= n; j ++) {
            do {
                p[j] = Rand() % N + 1;
            } while (!a[p[j]]);
            b[j] = a[p[j]], a[p[j]] = 0;
        }
        sort(p + 1, p + 1 + n);
        if (i == 1 || i == 5) {
            sort(b + 1, b + 1 + n);
        } else {
            sort(b + 1, b + 1 + n, greater<int>());
        }
        for (int j = 1; j <= n; j ++) {
            a[p[j]] = b[j];
        }
    }

    fprintf(f, "%d %d\n", N, Q);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    set<pair<int,int>> qs;
    for (int i = 1; i <= Q; i ++) {
        int l, r;
        do {
            l = Rand() % N + 1;
            r = Rand() % N + 1;
            if (l > r) swap(l, r);
        } while (qs.count(make_pair(l, r)));
        fprintf(f, "%d %d\n", l, r);
        qs.insert(make_pair(l, r));
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}


int main() {
    gen_one(100, 1);
    gen_one(100, 0);
    gen_one(3000, 1);
    gen_one(3000, 0);
    gen_one(200000, 1);
    gen_one(200000, 0);
    gen_one(1000000, 1);
    gen_one(1000000, 0);
    return 0;
}