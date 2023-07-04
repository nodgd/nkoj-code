#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(10567);
int sid, pid;
char fn[10000];

const int MAX_N = 200000 + 5;

void gen_one(int N) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    static int a[MAX_N];
    if (sid == 5) {
        for (int i = 1; i <= N; i ++) a[i] = i;
        shuffle(a + 1, a + 1 + N, Rand);
    } else {
        int n = N / 4;
        int Bs = sqrt(n);
        int Bn = (n - 1) / Bs + 1;
        static vector<int> b[MAX_N];
        for (int i = 0; i < Bn; i ++) b[i].clear();
        for (int i = 0; i < Bn; i ++) {
            for (int j = i * Bs + 1; j <= (i + 1) * Bs && j <= n; j ++) {
                b[i].push_back(j);
            }
            reverse(b[i].begin(), b[i].end());
        }
        for (int i = 1, k = Bn; i <= n; i ++) {
            for (; b[k].empty(); k --);
            int kk = k;
            for (; kk && (b[kk].empty() || Rand() % 3); kk --);
            if (b[kk].empty()) kk = k;
            a[i] = b[kk].back();
            b[kk].pop_back();
        }

        for (int i = n + 1; i <= N; i ++) a[i] = i;
        shuffle(a + n + 1, a + n * 2 + 1, Rand);
        for (int l = n * 2 + 1; l <= n * 3; l ++) {
            int r = min(l + 10, n * 3);
            shuffle(a + l, a + r + 1, Rand);
        }
        reverse(a + n * 3 + 1, a + N + 1);
        for (int l = n * 3 + 1; l <= N; l ++) {
            int r = min(l + 10, N);
            shuffle(a + l, a + r + 1, Rand);
        }
    }

    int M = sid == 4 ? 1 : 
            sid == 6 ? 1e6 : 
            1e5;
    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    set<long long> sx;
    long long X = sid == 1 ? 1e6 : 
                  1ll * N * N / 2 ;
    for (int i = 1; i <= M; i ++) {
        long long x;
        if (sid != 1 && sid != 4 && i > M - 5) X = 1e18;
        do {
            x = Rand() % X + 1;
            if (sid == 4) {
                x -= x % N;
                if (x == 0) x += N;
            }
        } while (sx.count(x));
        fprintf(f, "%lld\n", x);
        sx.insert(x);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(2000);

    sid = 2, pid = 0;
    gen_one(2000);

    sid = 3, pid = 0;
    gen_one(20000);

    sid = 4, pid = 0;
    gen_one(200000);

    sid = 5, pid = 0;
    gen_one(200000);

    sid = 6, pid = 0;
    gen_one(200000);
}