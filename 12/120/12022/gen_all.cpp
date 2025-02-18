#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(12021);
int pid;
char fn[1000];

const int MAX_N = 200000 + 15;

void gen_one(int N) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *fout = fopen(fn, "w");

    int K = 10;
    int Q = N;
    static int a[MAX_N], b[MAX_N];
    int n = N + K;
    if (pid == 2 || pid == 6) {
        for (int i = 1; i <= n; i ++) a[i] = b[i] = i;
    } else if (pid == 3 || pid == 7) {
        static pair<int,int> ab[MAX_N];
        for (int i = 1; i <= n; i ++) a[i] = b[i] = i;
        int m = 20;
        for (int i = 1; i <= n - m + 1; i ++) {
            shuffle(b + i, b + i + m, Rand);
        }
        for (int i = 1; i <= n; i ++) ab[i] = make_pair(a[i], b[i]);
        shuffle(ab + 1, ab + 1 + n, Rand);
        for (int i = 1; i <= n; i ++) a[i] = ab[i].first, b[i] = ab[i].second;
    } else if (pid == 4 || pid == 8) {
        for (int i = 1; i <= n; i ++) a[i] = b[i] = i;
        reverse(a + 1, a + 1 + n);
    } else {
        for (int i = 1; i <= n; i ++) a[i] = b[i] = i;
        shuffle(a + 1, a + 1 + n, Rand);
        shuffle(b + 1, b + 1 + n, Rand);
    }

    fprintf(fout, "%d %d %d\n", N, K, Q);
    for (int i = 1; i <= N + K; i ++) {
        fprintf(fout, "%d%c", a[i], i < N + K ? ' ' : '\n');
    }
    for (int i = 1; i <= N + K; i ++) {
        fprintf(fout, "%d%c", b[i], i < N + K ? ' ' : '\n');
    }
    set<pair<int,int>> qs;
    for (int i = 1; i <= Q; i ++) {
        int x, y;
        do {
            x = Rand() % 10 + 1;
            y = Rand() % (N + K) + 1;
        } while (qs.count(make_pair(x, y)));
        qs.insert(make_pair(x, y));
        fprintf(fout, "%d %d\n", x, y);
    }
    fclose(fout);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(1);
    gen_one(2e3);
    gen_one(2e3);
    gen_one(2e3);
    gen_one(2e3);

    gen_one(2e5);
    gen_one(2e5);
    gen_one(2e5);
    gen_one(2e5);
    gen_one(2e5);
}