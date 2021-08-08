#include <bits/stdc++.h>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline int read_int() {
    int x = 0;
    char ch = read_char(), flag = 0;
    while (ch != '-' && (ch < '0' || ch > '9')) {
        ch = read_char();
    }
    if (ch == '-') {
        flag = 1;
        ch = read_char();
    }
    for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
        x = x * 10 + (ch - '0');
    }
    return flag ? -x : x;
}

const int MAX_N = 50000 + 5;
const int Bs = 137;
const int MAX_BN = MAX_N / Bs + 5;

int N, M, ans;
int A, a[MAX_N], ar[MAX_N];
int Bn, bans[MAX_BN][MAX_BN];
int bc[MAX_BN][MAX_N], tc[MAX_N];

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        ar[i] = a[i];
    }
    sort(ar + 1, ar + 1 + N);
    A = unique(ar + 1, ar + 1 + N) - ar - 1;
    for (int i = 1; i <= N; i ++) {
        a[i] = lower_bound(ar + 1, ar + 1 + A, a[i]) - ar;
    }
    Bn = (N - 1) / Bs + 1;
    for (int br = 1; br <= Bn; br ++) {
        int *c = bc[br];
        for (int i = min(N, br * Bs); i >= 1; i --) c[a[i]] ++;
        for (int i = 1; i <= A; i ++) c[i] += c[i - 1];
    }
    for (int bl = Bn; bl >= 1; bl --) {
        int tans = 0, l = (bl - 1) * Bs + 1, r = min(N, bl * Bs);
        for (int i = l; i <= r; i ++) {
            for (int j = a[i] + 1; j <= A; j += j & -j) tans += tc[j];
            for (int j = a[i]; j >= 1; j -= j & -j) tc[j] ++;
        }
        for (int i = l; i <= r; i ++) {
            for (int j = a[i]; j >= 1; j -= j & -j) tc[j] = 0;
        }
        bans[bl][bl] = tans;
        for (int br = bl + 1; br <= Bn; br ++) {
            int *bcl = bc[br - 1], *bcr = bc[br];
            for (int i = l; i <= r; i ++) tans += bcr[a[i] - 1] - bcl[a[i] - 1];
            bans[bl][br] = bans[bl + 1][br] + tans;
        }
    }
    for (M = read_int(); M --; ) {
        int l = read_int(), r = read_int();
        l ^= ans, r ^= ans;
        int bl = (l - 2 + Bs + Bs) / Bs, br = r / Bs;
        if (bl > br + 1) {
            ans = 0;
            for (int i = l; i <= r; i ++) {
                for (int j = a[i] + 1; j <= A; j += j & -j) ans += tc[j];
                for (int j = a[i]; j >= 1; j -= j & -j) tc[j] ++;
            }
            for (int i = l; i <= r; i ++) {
                for (int j = a[i]; j >= 1; j -= j & -j) tc[j] = 0;
            }
        } else {
            ans = bans[bl][br];
            int ll = (bl - 1) * Bs + 1, rr = br * Bs;
            int *bcl = bc[bl - 1], *bcr = bc[br];
            for (int i = l; i < ll; i ++) {
                ans += bcr[a[i] - 1] - bcl[a[i] - 1];
                for (int j = a[i] + 1; j <= A; j += j & -j) ans += tc[j];
                for (int j = a[i]; j >= 1; j -= j & -j) tc[j] ++;
            }
            ans += (r - rr) * (rr - ll + 1);
            for (int i = rr + 1; i <= r; i ++) {
                ans -= bcr[a[i]] - bcl[a[i]];
                for (int j = a[i] + 1; j <= A; j += j & -j) ans += tc[j];
                for (int j = a[i]; j >= 1; j -= j & -j) tc[j] ++;
            }
            for (int i = l; i < ll; i ++) {
                for (int j = a[i]; j >= 1; j -= j & -j) tc[j] = 0;
            }
            for (int i = rr + 1; i <= r; i ++) {
                for (int j = a[i]; j >= 1; j -= j & -j) tc[j] = 0;
            }
        }
        printf("%d\n", ans);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}