#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11914);
int sid, pid;
char fn[1000];

const int MAX_N = 15000 + 5;

void gen_one(int N, int M) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    static int a[MAX_N];
    int T = 50;
    fprintf(f, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        int n = N;
        int ty = Rand() % 20;
        if (tid <= 40) ty = tid - 1 >> 1, n -= tid & 1;
        for (int i = 1; i <= n; i ++) a[i] = i;
        if (ty == 0 || ty == 1) {
            if (ty & 1) reverse(a + 1, a + 1 + n);
        } else if (ty == 2 || ty == 3) {
            int k = Rand() % (n / 3) + n / 3;
            reverse(a + 1, a + k);
            reverse(a + k, a + n + 1);
            if (ty & 1) reverse(a + 1, a + 1 + n);
        } else if (ty == 4 || ty == 5) {
            for (int k = 1; 1ll * k * k <= n * 5; k ++) {
                int l = Rand() % n + 1;
                int r = Rand() % n + 1;
                if (l > r) swap(l, r);
                reverse(a + l, a + r + 1);
            }
            if (ty & 1) reverse(a + 1, a + 1 + n);
        } else if (ty == 6 || ty == 7) {
            int k = sqrt(n);
            for (int l = 1; l <= n; l += k) {
                shuffle(a + l, a + min(n, l + k), Rand);
            }
            if (ty & 1) reverse(a + 1, a + 1 + n);
        } else if (ty == 8 || ty == 9) {
            shuffle(a + 1, a + 1 + n, Rand);
            sort(a + 1, a + 1 + n, [] (int x, int y) {
                return x % 2 < y % 2;
            });
            if (ty & 1) reverse(a + 1, a + 1 + n);
        } else if (ty == 10 || ty == 11) {
            sort(a + 1, a + 1 + n, [] (int x, int y) {
                return x % 2 < y % 2;
            });
            for (int k = 1; k <= 5; k ++) {
                int l, r;
                do {
                    l = Rand() % n + 1;
                    r = Rand() % n + 1;
                } while (l > r || r > n / 2);
                sort(a + l, a + r + 1);
                if (Rand() & 1) reverse(a + l, a + r + 1);
                do {
                    l = Rand() % n + 1;
                    r = Rand() % n + 1;
                } while (l > r || l <= n / 2);
                sort(a + l, a + r + 1);
                if (Rand() & 1) reverse(a + l, a + r + 1);
            }
            if (ty & 1) reverse(a + 1, a + 1 + n);
        } else if (ty == 12 || ty == 13) {
            static int n2, rev[MAX_N];
            for (n2 = 1; n2 < n; n2 <<= 1);
            for (int i = 0, j = 0; i < n; i ++) {
                rev[i] = j;
                for (int k = 1; (j ^= k) < k; k <<= 1);
            }
            sort(a + 1, a + 1 + n, [&] (int x, int y) {
                return rev[x] < rev[y];
            });
            if (ty & 1) reverse(a + 1, a + 1 + n);
        } else if (ty == 14 || ty == 15) {
            int k = 0, pc = 0;
            for (int i = 1; i <= 5; i ++) {
                int kk = Rand() % n + 1, pcc = __builtin_popcount(kk);
                if (pc < pcc) k = kk, pc = pcc;
            }
            sort(a + 1, a + 1 + n, [&] (int x, int y) {
                return (x ^ k) < (y ^ k);
            });
            if (ty & 1) reverse(a + 1, a + 1 + n);
        } else if (ty == 16 || ty == 17) {
            int k = 0, pc = 0;
            for (int i = 1; i <= 5; i ++) {
                int kk = Rand() % n + 1, pcc = __builtin_popcount(kk);
                if (pc < pcc) k = kk, pc = pcc;
            }
            shuffle(a + 1, a + 1 + n, Rand);
            sort(a + 1, a + 1 + n, [&] (int x, int y) {
                return (x & k) < (y & k);
            });
            if (ty & 1) reverse(a + 1, a + 1 + n);
        } else if (ty == 18 || ty == 19) {
            static int v[MAX_N];
            for (int i = 1; i <= n; i ++) v[i] = 0;
            for (int k = 1; k <= n / 3; k ++) {
                int x, y;
                do {
                    x = Rand() % n + 1;
                    y = Rand() % n + 1;
                } while (v[x] || v[y]);
                swap(a[x], a[y]);
                v[x] = v[y] = 1;
            }
            if (ty & 1) reverse(a + 1, a + 1 + n);
        } else {
            assert(0);
        }

        fprintf(f, "%d %d\n", n, M);
        for (int i = 1; i <= n; i ++) {
            fprintf(f, "%d%c", a[i] - 1, i < n ? ' ' : '\n');
        }
        sort(a + 1, a + 1 + n);
        for (int i = 1; i <= n; i ++) {
            assert(a[i] == i);
        }
    }
    fclose(f);
    sprintf(fn, "cp spj_nkoj.cpp data/%d-%02d.out", sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(6, 100);

    sid = 2, pid = 0;
    gen_one(50, 100);

    sid = 3, pid = 0;
    gen_one(100, 100);

    sid = 4, pid = 0;
    gen_one(1000, 100);

    sid = 5, pid = 0;
    gen_one(15000, 100);
    
    sid = 6, pid = 0;
    gen_one(15000, 50);
    
    sid = 7, pid = 0;
    gen_one(15000, 30);
    gen_one(15000, 30);
    gen_one(15000, 30);
    gen_one(15000, 30);
}