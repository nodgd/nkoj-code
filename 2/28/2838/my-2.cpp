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
i64 x[MAX_N], g[MAX_N], d[MAX_N];
i64 v[MAX_N], f[MAX_N], ans;

void quick_sort(int l, int r) {
    int i = l, j = r;
    i64 m = v[l + r >> 1], t;
    while (i <= j) {
        for (; v[i] < m; i ++);
        for (; m < v[j]; j --);
        if (i <= j) {
            t = v[i], v[i] = v[j], v[j] = t;
            i ++, j --;
        }
    }
    if (l < j) quick_sort(l, j);
    if (i < r) quick_sort(i, r);
}

int binary_search(int val) {
    int l = 0, r = n;
    while (l < r) {
        int mid = l + r + 1 >> 1;
        if (v[mid] <= val) {
            l = mid;
        } else {
            r = mid - 1;
        }
    }
    return l;
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        x[i] = read_int();
        g[i] = read_int() + g[i - 1];
        d[i] = read_int() + d[i - 1];
        v[i] = d[i - 1] - x[i];
    }
    quick_sort(1, N);
    v[0] = -INF64;
    for (int i = 1; i <= N; i ++) {
        if (v[i] != v[n] || n == 0) {
            v[++ n] = v[i];
        }
    }
    for (int i = 1; i <= n; i ++) {
        f[i] = INF64;
    }
    for (int i = 1; i <= N; i ++) {
        int j = binary_search(d[i - 1] - x[i]);
        for (; j <= n; j += j & -j) {
            f[j] = min(f[j], g[i - 1]);
        }
        j = binary_search(d[i] - x[i]);
        for (; j >= 1; j -= j & -j) {
            ans = max(ans, g[i] - f[j]);
        }
    }
    printf("%lld\n", ans);
    return 0;
}