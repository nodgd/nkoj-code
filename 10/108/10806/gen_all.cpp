#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(0x108bb);
int pid;
char fn[1000];

typedef long long i64;
const int MAX_K = 100 + 5;

void gen_one(i64 N_, i64 K_, i64 S_) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int T = 20;
    fprintf(f, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        i64 K = K_;
        static i64 a[MAX_K], b[MAX_K];
        set<i64> sa;
        for (int i = 1; i <= K; i ++) {
            i64 A = 1 << min(max(i - 5, 3), 18);
            A = max(10ll, min(20000ll, min(S_, A)));
            do {
                a[i] = Rand() % (A + 1);
            } while (sa.count(a[i]));
            sa.insert(a[i]);
        }
        sort(a + 1, a + 1 + K);
        if (S_ <= 1e6 && a[1] > 0) a[1] = 0;
        if (S_ > 1e6 && a[1] > 1) a[1] = 1;

        i64 N = N_ - Rand() % (N_ / 2);
        i64 S__ = S_;
        if (1.0 * N * a[K] < 1e18) S__ = min(S__, N * a[K]);
        i64 S;
        do {
            S = 0;
            for (int i = 1; i <= K; i ++) b[i] = 0;
            for (int i = 59, j; i >= 0; i --) {
                if (~N >> i & 1) continue;
                for (int rd = 0; rd <= 1e6; rd ++, j = 1) {
                    j = Rand() % K + 1;
                    if (1.0 * a[2] * (1ll << i) > S_ - S) j = 1;
                    // fprintf(stderr, "j: i=%d, S=%lld, S__=%lld, a[1]=%lld, a[K]=%lld\n", i, S, S_, a[1], a[K]);
                    if (1.0 * a[j] * (1ll << i) > S_ - S) continue;
                    if (a[j] << i > S_ - S) continue;
                    break;
                }
                b[j] += 1ll << i;
                S += a[j] << i;
            }
            // fprintf(stderr, "S=%lld, S_=%lld\n", S, S__);
        } while (S < S__ / 2);

        fprintf(f, "%lld %lld %lld\n", N, S, K);
        for (int i = 1; i <= K; i ++) {
            fprintf(f, "%lld%c", a[i], i < K ? ' ' : '\n');
        }
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(8, 8, 1e18);
    gen_one(18, 18, 1e18);
    gen_one(100, 100, 1e18);
    gen_one(100, 100, 1e18);

    gen_one(1e18, 100, 100);
    gen_one(1e18, 100, 1000);
    gen_one(1e18, 100, 1e6);
    gen_one(1e18, 100, 1e6);

    gen_one(1e18, 100, 1e18);
    gen_one(1e18, 100, 1e18);

    pid = 101;
    gen_one(100, 100, 1e18);
    gen_one(1e18, 100, 1000);
    gen_one(1e18, 100, 1e18);

    return 0;
}