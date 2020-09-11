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

const int MAX_N = 100000 + 5;
const i64 INF64 = 1e18;

int N, n;
struct Node {
    i64 x, g, d;
    inline bool operator < (const Node &p) const {
        return x < p.x;
    }
} a[MAX_N];
i64 v[MAX_N], f[MAX_N], ans;

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i].x = read_int();
        a[i].g = read_int();
        a[i].d = read_int();
    }
    sort(a + 1, a + 1 + N);
    for (int i = 1; i <= N; i ++) {
        a[i].g += a[i - 1].g;
        a[i].d += a[i - 1].d;
        v[i] = a[i - 1].d - a[i].x;
    }
    sort(v + 1, v + 1 + N);
    n = unique(v + 1, v + 1 + N) - v - 1;
    for (int i = 1; i <= n; i ++) {
        f[i] = INF64;
    }
    for (int i = 1; i <= N; i ++) {
        int j = lower_bound(v + 1, v + 1 + n, a[i - 1].d - a[i].x) - v;
        for (; j <= n; j += j & -j) {
            f[j] = min(f[j], a[i - 1].g);
        }
        j = upper_bound(v + 1, v + 1 + n, a[i].d - a[i].x) - v - 1;
        for (; j >= 1; j -= j & -j) {
            ans = max(ans, a[i].g - f[j]);
        }
    }
    printf("%lld\n", ans);
    return 0;
}