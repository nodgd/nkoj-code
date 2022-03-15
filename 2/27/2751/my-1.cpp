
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
const int Bs = 183;
const int MAX_B = MAX_N / Bs + 5;

int N, M, A, Bn, ans;
int a[MAX_N], ar[MAX_N];
int bans[MAX_B][MAX_B], bcnt[MAX_B][MAX_N], cnt[MAX_N];

int main() {
    N = read_int(), M = read_int();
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
    for (int bl = 0; bl < Bn; bl ++) {
        int *c = bcnt[bl], v = 0, t = 0;
        for (int br = bl; br < Bn; br ++) {
            int l = br * Bs + 1, r = min(N, (br + 1) * Bs);
            for (int i = l; i <= r; i ++) {
                int t_ = ++ c[a[i]];
                if (t < t_ || t == t_ && v > a[i]) t = c[v = a[i]];
            }
            bans[bl][br] = v;
        }
    }
    for (int k = 1; k <= M; k ++) {
        int l = read_int(), r = read_int();
        l = (l + ans - 1) % N + 1;
        r = (r + ans - 1) % N + 1;
        if (l > r) swap(l, r);
        int bl = (l - 2 + Bs) / Bs, br = r / Bs - 1;
        int v = 0, t = 0;
        if (bl > br) {
            for (int i = l; i <= r; i ++) {
                int t_ = ++ cnt[a[i]];
                if (t < t_ || t == t_ && v > a[i]) t = cnt[v = a[i]];
            }
            for (int i = l; i <= r; i ++) cnt[a[i]] = 0;
        } else {
            int ll = bl * Bs + 1, rr = (br + 1) * Bs;
            int *c1 = bcnt[bl], *c0 = bcnt[br + 1];
            v = bans[bl][br], t = c1[v] - c0[v];
            for (int i = l; i < ll; i ++) {
                int t_ = c1[a[i]] - c0[a[i]] + ++ cnt[a[i]];
                if (t < t_ || t == t_ && v > a[i]) t = t_, v = a[i];
            }
            for (int i = r; i > rr; i --) {
                int t_ = c1[a[i]] - c0[a[i]] + ++ cnt[a[i]];
                if (t < t_ || t == t_ && v > a[i]) t = t_, v = a[i];
            }
            for (int i = l; i < ll; i ++) cnt[a[i]] = 0;
            for (int i = r; i > rr; i --) cnt[a[i]] = 0;
        }
        printf("%d\n", ans = ar[v]);
    }
    return 0;
}