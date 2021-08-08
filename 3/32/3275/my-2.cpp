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

const int MAX_N = 40000 + 5;
const int Bs = 257;
const int MAX_BN = MAX_N / Bs + 5;

int N, M, Bn, ans;
int A, a[MAX_N], ar[MAX_N];
int ba[MAX_BN][MAX_BN];
int bal[MAX_BN][MAX_BN];
int bar[MAX_BN][MAX_BN];
int bc[MAX_BN][MAX_N];
int tc[MAX_N];

void init() {
    for (int i = 1; i <= N; i ++) ar[i] = a[i];
    sort(ar + 1, ar + 1 + N);
    A = unique(ar + 1, ar + 1 + N) - ar - 1;
    for (int i = 1; i <= N; i ++) {
        a[i] = lower_bound(ar + 1, ar + 1 + A, a[i]) - ar;
    }
    Bn = (N - 1) / Bs + 1;
    for (int br = 1; br <= Bn; br ++) {
        int *c = bc[br], t = 0;
        for (int bl = br; bl >= 1; bl --) {
            int l = (bl - 1) * Bs + 1, r = min(N, bl * Bs);
            for (int i = r; i >= l; i --) {
                for (int j = a[i] - 1; j >= 1; j -= j & -j) t += c[j];
                for (int j = a[i]; j <= A; j += j & -j) c[j] ++;
            }
            ba[bl][br] = t;
        }
    }
}
void modify(int k, int v) {
    int bk = (k - 1) / Bs + 1, t;
    int ll = (bk - 1) * Bs + 1, rr = min(N, bk * Bs);
    for (int bl = bk, t = 0; bl >= 1; bl --) {
        if (bl == bk) {
            for (int i = (bk - 1) * Bs + 1; i < k; i ++) {
                t += (a[i] > v) - (a[i] > a[k]);
            }
        } else {
            int *bcl = bc[bl - 1], *bcr = bc[bl];
            for (int j = a[k]; j >= 1; j -= j & -j) t += bcr[j] - bcl[j];
            for (int j = v; j >= 1; j -= j & -j) t -= bcr[j] - bcl[j];
        }
        for (int j = bk; j <= Bn; j += j & -j) bal[bl][j] += t;
    }
    for (int br = bk, t = 0; br <= Bn; br ++) {
        if (bk == br) {
            for (int i = min(N, bk * Bs); i > k; i --) {
                t += (v > a[i]) - (a[k] > a[i]);
            }
        } else {
            int *bcl = bc[br - 1], *bcr = bc[br];
            for (int j = a[k] - 1; j >= 1; j -= j &-j) t -= bcr[j] - bcl[j];
            for (int j = v - 1; j >= 1; j -= j & -j) t += bcr[j] - bcl[j];
        }
        for (int j = bk; j >= 1; j -= j & -j) bar[j][br] += t;
    }
    for (int br = bk; br <= Bn; br ++) {
        int *c = bc[br];
        for (int j = a[k]; j <= A; j += j & -j) c[j] --;
        for (int j = v; j <= A; j += j & -j) c[j] ++;
    }
    a[k] = v;
}
void query(int l, int r) {
    int bl = (l - 2 + Bs + Bs) / Bs, br = r / Bs;
    if (bl > br + 1) {
        for (int i = l; i <= r; i ++) {
            for (int j = a[i] + 1; j <= A; j += j & -j) ans += tc[j];
            for (int j = a[i]; j >= 1; j -= j & -j) tc[j] ++;
        }
        for (int i = l; i <= r; i ++) {
            for (int j = a[i]; j >= 1; j -= j & -j) tc[j] = 0;
        }
    } else {
        ans = ba[bl][br];
        for (int j = br; j >= 1; j -= j & -j) ans += bal[bl][j];
        for (int j = bl; j <= Bn; j += j & -j) ans += bar[j][br];
        int ll = min(N, (bl - 1) * Bs) + 1, rr = min(N, br * Bs);
        int *bcl = bc[bl - 1], *bcr = bc[br];
        for (int i = l; i < ll; i ++) {
            for (int j = a[i] + 1; j <= A; j += j & -j) ans += tc[j];
            for (int j = a[i]; j >= 1; j -= j & -j) tc[j] ++;
            for (int j = a[i] - 1; j >= 1; j -= j & -j) ans += bcr[j] - bcl[j];
        }
        ans += (r - rr) * (rr - ll + 1);
        for (int i = rr + 1; i <= r; i ++) {
            for (int j = a[i] + 1; j <= A; j += j & -j) ans += tc[j];
            for (int j = a[i]; j >= 1; j -= j & -j) tc[j] ++;
            for (int j = a[i]; j >= 1; j -= j & -j) ans -= bcr[j] - bcl[j];
        }
        for (int i = l; i < ll; i ++) {
            for (int j = a[i]; j >= 1; j -= j & -j) tc[j] = 0;
        }
        for (int i = rr + 1; i <= r; i ++) {
            for (int j = a[i]; j >= 1; j -= j & -j) tc[j] = 0;
        }
    }
}
int main() {
    N = read_int(), M = read_int();
    for (int i = 1; i <= N; i ++) a[i] = read_int();
    init();
    for (; M --; ) {
        int op = read_int(), l = read_int(), r = read_int();
        l = (l + ans) % N + 1, r = (r + ans) % N + 1;
        if (l > r) swap(l, r);
        if (op == 1) {
            op = a[l], modify(l, a[r]), modify(r, op);
        } else {
            ans = 0, query(l, r);
            printf("%d\n", ans);
        }
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}