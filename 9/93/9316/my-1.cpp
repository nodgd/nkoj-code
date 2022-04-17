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

typedef long long i64;
const int MAX_N = 200000 + 5;

int N, M;
struct Pair {
    int w, h;
    bool operator < (const Pair &t) const {
        return h < t.h;
    }
} a[MAX_N];
int W, W_, w[MAX_N];
int L, R, c[MAX_N];
i64 ans, s[MAX_N];

inline void modify(int j, int ty) {
    for (int wj = w[j] * ty; j <= W; j += j & -j) {
        c[j] += ty, s[j] += wj;
    }
}
inline i64 query() {
    int i = 0, c_ = M - 2;
    i64 s_ = 0;
    for (int j = W_; j; j >>= 1) {
        if (i + j <= W && c_ > c[i + j]) {
            c_ -= c[i + j], s_ += s[i + j], i += j;
        }
    }
    return s_ + 1ll * c_ * w[i + 1];
}
i64 move_to(int l, int r) {
    for (; L > l; modify(a[-- L].w, 1)); 
    for (; R < r; modify(a[++ R].w, 1));
    for (; L < l; modify(a[L ++].w, -1));
    for (; R > r; modify(a[R --].w, -1));
    i64 tmp = query();
    tmp += w[a[l - 1].w] + w[a[r + 1].w];
    tmp -= a[r + 1].h - a[l - 1].h << 1;
    return tmp;
}
void solve(int il, int ir, int jl, int jr) {
    int im = il + ir >> 1, jm = -1, jr_ = min(jr, im - M + 1);
    i64 res = -1e18;
    for (int j = jl; j <= jr_; j ++) {
        i64 tmp = move_to(j + 1, im - 1);
        if (res < tmp) res = tmp, jm = j;
    }
    ans = max(ans, res);
    if (il < im && jl <= jm) solve(il, im - 1, jl, jm);
    if (im < ir) solve(im + 1, ir, max(jm, jl), jr);
}

int main() {
    N = read_int(), M = read_int();
    for (int i = 1; i <= N; i ++) {
        w[i] = a[i].w = read_int();
        a[i].h = read_int();
    }
    sort(a + 1, a + 1 + N);
    sort(w + 1, w + 1 + N);
    W = unique(w + 1, w + 1 + N) - w - 1;
    for (int i = 1; i <= N; i ++) {
        a[i].w = lower_bound(w + 1, w + 1 + W, a[i].w) - w;
        a[i].w = W + 1 - a[i].w;
    }
    reverse(w + 1, w + 1 + W);
    for (W_ = 1; W_ << 1 <= W; W_ <<= 1);
    ans = -1e18, L = 1, R = 0;
    solve(1, N, 1, N);
    printf("%lld\n", ans);
    return 0;
}