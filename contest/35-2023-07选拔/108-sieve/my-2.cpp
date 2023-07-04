#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline i64 read_int() {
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

const int K = 16;
const int M = 6845616;  // M = 1e18 / 53 / 47 / 43 / 41 / 37 / 31 / 29;
const int p[20] = {1, 2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, };

i64 s[K + 5], w[K + 5];
int *f[K + 5];      // f[k][n] 表示 1~n 有多少个数与 p[1..k] 的乘积互质

void init() {
    s[0] = 1, w[0] = 1;
    for (int i = 1; i <= K; i ++) {
        s[i] = s[i - 1] * p[i];
        if (1.0 * s[i - 1] * p[i] > 1e18) {
            s[i] = (i64)1e18 + 1;
        }
        w[i] = w[i - 1] * (p[i] - 1);
    }
    f[0] = new int[2];
    f[0][0] = 0, f[0][1] = 1;
    for (int k = 1; k <= K; k ++) {
        i64 L0 = min(s[k - 1], M + 0ll), L = min(s[k], M + 0ll);
        f[k] = new int[L + 1];
        for (int i = 1; i <= L0; i ++) {
            f[k][i] = f[k - 1][i];
        }
        if (L0 < L) {
            for (int i = L0 + 1, d = s[k - 1]; i <= L; i ++) {
                f[k][i] = f[k][i - d];
            }
        }
        for (int i = 0, d = p[k]; i <= L; i += d) {
            f[k][i] = 0;
        }
    }
    for (int k = 0; k <= K; k ++) {
        int L = min(s[k], (i64)M);
        for (int i = 1; i <= L; i ++) {
            f[k][i] += f[k][i - 1];
        }
    }
}

i64 solve(i64 n, int k) {
    if (n <= s[k] && n <= M) {
        return f[k][n];
    } else if (!k) {
        return n;
    } else if (n >= s[k]) {
        return w[k] * (n / s[k]) + solve(n % s[k], k);
    } else {
        return solve(n, k - 1) - solve(n / p[k], k - 1);
    }
}

int main() {
    init();
    for (int T = read_int(); T --; ) {
        i64 n = read_int(), k = read_int();
        for (; k && p[k] > n; k --);
        i64 res = solve(n, k);
        printf("%lld\n", res + k - 1);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}