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

const int MAX_N = 200000 + 5;

int N, M, n, m;
int A, B, a[MAX_N], b[MAX_N];

int main() {
    N = read_int(), M = read_int();
    for (int i = 1; i <= M; i ++) {
        int x = read_int(), y = read_int();
        a[x] ^= 1, a[y] ^= 1;
    }
    n = read_int(), m = read_int();
    for (int i = 1; i <= m; i ++) {
        int x = read_int(), y = read_int();
        b[x] ^= 1, b[y] ^= 1;
    }
    for (int i = 1; i <= N; i ++) A += a[i];
    for (int i = 1; i <= n; i ++) B += b[i];
    if (abs(A - B) > 2) return printf("No\n"), 0;
    printf("Yes\n");
    int j0 = 1, j1 = 1, j, k = 2;
    for (int i = 1; i <= n; i ++) {
        for (; j0 <= N && a[j0]; j0 ++);
        for (; j1 <= N && !a[j1]; j1 ++);
        // printf("i=%d, j0=%d,j1=%d, k=%d,A=%d,B=%d\n", i, j0, j1, k, A, B);
        if (j0 < j1) {
            j = !b[i] || abs(A + 1 - B) < k ? j0 : j1;
        } else {
            j = b[i] || abs(A - 1 - B) < k ? j1 : j0;
        }
        printf("%d%c", j, i < n ? ' ' : '\n');
        k -= a[j] ^ b[i];
        a[j] ? j1 ++, A -- : j0 ++;
        B -= b[i];
    }
    return 0;
}