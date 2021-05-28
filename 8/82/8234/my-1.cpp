#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline i64 read_i64() {
    i64 x = 0;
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

int N, Q, D, E;
i64 M, a[MAX_N], aa[MAX_N];
int el[100], er[100];
i64 f[100];
struct Seat {
    i64 len, cnt, k;
} e[100], d[MAX_N * 100];
i64 sc[MAX_N * 100];

inline bool cmp_by_len_k(const Seat &a, const Seat &b) {
    return a.len > b.len || a.len == b.len && a.k < b.k;
}
void quick_sort(int l, int r) {
    int i = l, j = r;
    for (Seat m = d[l + r >> 1], t; i <= j; ) {
        for (; cmp_by_len_k(d[i], m); i ++);
        for (; cmp_by_len_k(m, d[j]); j --);
        if (i <= j) t = d[i], d[i] = d[j], d[j] = t, i ++, j --;
    }
    if (l < j) quick_sort(l, j);
    if (i < r) quick_sort(i, r);
}
void simulate(i64 x, i64 k) {
    i64 y = x + 1, cx = 1, cy = 0, u, v, cu, cv;
    for (E = 0; x >= 0 && x * cx + y * cy; x = u, y = v, cx = cu, cy = cv) {
        if (y && cy) {if (E && e[E].len == y) e[E].cnt += cy; else e[++ E] = (Seat) {y, cy, k};}
        if (x && cx) {if (E && e[E].len == x) e[E].cnt += cx; else e[++ E] = (Seat) {x, cx, k};}
        u = x - 1 >> 1, v = y >> 1, cu = x & 1 ? cx * 2 + cy : cx, cv = x & 1 ? cy : cx + cy * 2;
    }
}
i64 solve(i64 b) {
    if (b <= N) return a[b];
    int i = lower_bound(sc + 1, sc + 1 + D, b - N) - sc;
    i64 al = aa[d[i].k - 1], ar = aa[d[i].k], z = d[i].len;
    b -= N + sc[i - 1];
    simulate(ar - al - 1, d[i].k);
    for (int j = E; j >= 1; j --) {
        for (int &jl = el[j] = j; jl <= E && e[jl].len > e[j].len - 1 >> 1; jl ++);
        for (int &jr = er[j] = j; jr <= E && e[jr].len > e[j].len - 0 >> 1; jr ++);
        f[j] = e[j].len < z ? 0 : e[j].len == z ? 1 : f[el[j]] + f[er[j]];
    }
    for (int j = 1; j <= E && e[j].len > z; j ++) {
        if (e[j].len != ar - al - 1) continue;
        if (b <= f[el[j]]) ar = al + ar >> 1;
        else b -= f[el[j]], al = al + ar >> 1;
    }
    for (int j = 1; j <= E; j ++) f[j] = 0;
    return al + ar >> 1;
}
int main() {
    M = read_i64(), N = read_i64(), Q = read_i64();
    for (int i = 1; i <= N; i ++) aa[i] = a[i] = read_i64();
    sort(aa + 1, aa + 1 + N), aa[N + 1] = M + 1;
    fprintf(stderr, "1clock=%d\n", clock());
    for (int i = 1; i <= N + 1; i ++) {
        simulate(aa[i] - aa[i - 1] - 1, i);
        for (int j = 1; j <= E; j ++) d[++ D] = e[j];
    }
    fprintf(stderr, "2clock=%d\n", clock());
    quick_sort(1, D);
    for (int i = 1; i <= D; i ++) sc[i] = sc[i - 1] + d[i].cnt;
    fprintf(stderr, "3clock=%d\n", clock());
    for (; Q --; ) printf("%lld\n", solve(read_i64()));
    fprintf(stderr, "4clock=%d\n", clock());
    return 0;
}