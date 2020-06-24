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

int N, M, A, B, ans;
int a[MAX_N], b[MAX_N];

void discretization(int x[], int &n) {
    static int xr[MAX_N];
    for (int i = 1; i <= n; i ++) {
        xr[i] = x[i];
    }
    sort(xr + 1, xr + 1 + n);
    int nn = unique(xr + 1, xr + 1 + n) - xr - 1;
    for (int i = 1; i <= n; i ++) {
        x[i] = lower_bound(xr + 1, xr + 1 + nn, x[i]) - xr;
    }
    n = nn;
}

int n, c[MAX_N], llt[MAX_N], lle[MAX_N], f[MAX_N];
void BIT_modify(int x[], int l, int r, int v) {
    for (int i = l; i <= r; i ++) {
        for (int j = x[i]; j <= n; j += j & -j) {
            c[j] += v;
        }
    }
}
int BIT_query(int x) {
    int res = 0;
    for (int j = x; j >= 1; j -= j & -j) {
        res += c[j];
    }
    return res;
}

inline bool kmp_check(int x, int lt, int le) {
    return BIT_query(x - 1) == lt && BIT_query(x) == le;
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    for (int i = 1; i <= M; i ++) {
        b[i] = read_int();
    }
    discretization(a, A = N);
    discretization(b, B = M);

    n = B;
    for (int i = 1; i <= M; i ++) {
        llt[i] = BIT_query(b[i] - 1);
        lle[i] = BIT_query(b[i]);
        BIT_modify(b, i, i, 1);
    }
    memset(c + 1, 0, sizeof(int) * n);

    f[1] = 0;
    for (int i = 2, j = 0; i <= M; i ++) {
        for (; j && !kmp_check(b[i], llt[j + 1], lle[j + 1]); j = f[j]) {
            BIT_modify(b, i - j, i - f[j] - 1, -1);
        }
        if (kmp_check(b[i], llt[j + 1], lle[j + 1])) {
            BIT_modify(b, i, i, 1);
            j ++;
        }
        f[i] = j;
    }
    memset(c + 1, 0, sizeof(int) * n);

    n = A;
    for (int i = 1, j = 0; i <= N; i ++) {
        for (; j && !kmp_check(a[i], llt[j + 1], lle[j + 1]); j = f[j]) {
            BIT_modify(a, i - j, i - f[j] - 1, -1);
        }
        if (kmp_check(a[i], llt[j + 1], lle[j + 1])) {
            BIT_modify(a, i, i, 1);
            j ++;
        }
        if (j == M) {
            printf("%d ", i - j + 1);
            ans ++;
            BIT_modify(a, i - j + 1, i - f[j], -1);
            j = f[j];
        }
    }
    printf(ans ? "\n" : "-1\n");
    return 0;
}