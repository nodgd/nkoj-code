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

const int MAX_N = 5000 + 5;
const int MAX_A = 2000000 + 5;

int N, Q, A;
int a[MAX_N], cnt[MAX_A];
i64 f[MAX_N][MAX_N];

int main() {
    N = read_int();
    Q = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        A = max(A, a[i] >= 0 ? a[i] : -a[i]);
    }
    for (int l = N - 2; l >= 1; l --) {
        i64 *f0 = f[l], *f1 = f[l + 1]; 
        for (int r = l + 2, t; r <= N; r ++) {
            cnt[a[r - 1] + A] ++;
            f0[r] = f0[r - 1] + f1[r] - f1[r - 1];
            t = -(a[l] + a[r]);
            if (-A <= t && t <= A) {
                f0[r] += cnt[t + A];
            }
        }
        for (int r = l + 1; r < N; r ++) {
            cnt[a[r] + A] = 0;
        }
    }
    while (Q --) {
        int l = read_int();
        int r = read_int();
        printf("%lld\n", f[l][r]);
    }
    return 0;
}