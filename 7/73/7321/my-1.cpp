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

int N, M, K, L0, L1, A;
int a[MAX_N], af[MAX_N];
int n[4], b[4][MAX_N], bc[MAX_N];
i64 ans, s[4][MAX_N], bs[MAX_N];

void bit__insert(int val) {
    // printf("insert:%d\n", val);
    int j = lower_bound(a + 1, a + 1 + A, val) - a;
    for (; j <= A; j += j & -j) {
        bc[j] ++;
        bs[j] += val;
    }
}
i64 bit__query(int cnt) {
    // printf("query: cnt=%d\n", cnt);
    int j = 0, d = 1, c = 0;
    i64 s = 0;
    for (; d <= A; d <<= 1);
    for (d >>= 1; d >= 1; d >>= 1) {
        if (j + d <= A && c + bc[j + d] <= cnt) {
            j += d;
            c += bc[j];
            s += bs[j];
        }
    }
    s += 1ll * (cnt - c) * a[j + 1];
    return s;
}

int main() {
    N = read_int();
    M = read_int();
    K = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    L0 = read_int();
    for (int i = 1; i <= L0; i ++) {
        int k = read_int();
        af[k] |= 1;
    }
    L1 = read_int();
    for (int i = 1; i <= L1; i ++) {
        int k = read_int();
        af[k] |= 2;
    }
    for (int i = 1; i <= N; i ++) {
        int k = af[i];
        b[k][++ n[k]] = a[i];
    }
    for (int k = 0; k < 4; k ++) {
        sort(b[k] + 1, b[k] + 1 + n[k]);
        for (int i = 1; i <= n[k]; i ++) {
            s[k][i] = s[k][i - 1] + b[k][i];
        }
    }
    printf("n = %d %d %d %d\n", n[3], n[2], n[1], n[0]);
    ans = 1.1e18;
    sort(a + 1, a + 1 + N);
    A = unique(a + 1, a + 1 + N) - a - 1;
    int i_min = max(max(max(max(K - n[1], K - n[2]), M - n[0] - n[1] - n[2]), K + K - M), 0);
    printf("i_min=%d\n", i_min);
    for (; n[0] >= 1; bit__insert(b[0][n[0] --]));
    for (int i = i_min; i <= n[3]; i ++) {
        for (; n[1] > K - i && n[1]; bit__insert(b[1][n[1] --]));
        for (; n[2] > K - i && n[2]; bit__insert(b[2][n[2] --]));
        printf("i=%d, n = %d %d %d %d\n", i, n[3], n[2], n[1], n[0]);
        i64 res = bit__query(M - i - max(K - i, 0) * 2);
        printf("    res=%lld\n", res);
        res += s[3][i] + s[2][K - i] + s[1][K - i];
        printf("    res=%lld\n", res);
        ans = min(ans, res);
    }
    printf("%lld\n", ans > 1e18 ? -1ll : ans);
    return 0;
}