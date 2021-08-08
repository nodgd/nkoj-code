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

const int MAX_N = 100000 + 5;
const int Bs = 179;
const int MAX_BN = MAX_N / Bs + 5;

int N, M, C, N_, Bn, ans;
int ar[MAX_N], ap[MAX_N], a[MAX_N];
int bans[MAX_BN][MAX_BN];
int bcnt[MAX_BN][MAX_N];
int cnt[MAX_N];

inline void push(int x, int &t, int c[], int c0 = 0) {
    c0 += c[x] ++;
    if (c0 & 1) t ++;
    else if (c0 >= 2) t --;
}

int main() {
    N = read_int(), C = read_int(), M = read_int(), N_ = N;
    for (int i = 1; i <= N; i ++) cnt[ar[i] = read_int()] ++;
    for (int i = 1, &j = N = 0; i <= N_; ap[i ++] = j) if (cnt[ar[i]] >= 2) a[++ j] = ar[i];
    for (int i = 1; i <= C; i ++) cnt[i] = 0;
    for (int i = 1; i <= N; i ++) ar[i] = a[i];
    sort(ar + 1, ar + 1 + N);
    Bn = unique(ar + 1, ar + 1 + N) - ar - 1;
    for (int i = 1; i <= N; i ++) a[i] = lower_bound(ar + 1, ar + 1 + Bn, a[i]) - ar;
    Bn = (N - 1) / Bs + 1;
    for (int br = 0; br < Bn; br ++) {
        for (int bl = br, *cr = bcnt[br], t = 0; bl >= 0; bl --) {
            int l = bl * Bs + 1, r = min((bl + 1) * Bs, N);
            for (int i = r; i >= l; i --) push(a[i], t, cr);
            bans[bl][br] = t;
        }
    }
    for (int k = 1; k <= M; k ++) {
        int l = read_int(), r = read_int();
        l = (l + ans) % N_ + 1, r = (r + ans) % N_ + 1;
        if (l > r) swap(l, r);
        l = ap[l - 1] + 1, r = ap[r];
        int bl = (l - 2 + Bs) / Bs, br = r / Bs - 1;
        if (bl > br + 1) {
            ans = 0;
            for (int i = l; i <= r; i ++) push(a[i], ans, cnt);
            for (int i = l; i <= r; i ++) cnt[a[i]] = 0;
        } else {
            ans = bans[bl][br];
            int ll = bl * Bs + 1, rr = (br + 1) * Bs;
            int *bcl = bcnt[bl ? bl - 1 : MAX_BN - 1];
            int *bcr = bcnt[br >= 0 ? br : MAX_BN - 1];
            for (int i = l; i < ll; i ++) push(a[i], ans, cnt, bcr[a[i]] - bcl[a[i]]);
            for (int i = r; i > rr; i --) push(a[i], ans, cnt, bcr[a[i]] - bcl[a[i]]);
            for (int i = l; i < ll; i ++) cnt[a[i]] = 0;
            for (int i = r; i > rr; i --) cnt[a[i]] = 0;
        }
        printf("%d\n", ans);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}