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
inline int read_string(char* s) {
    char* s0 = s;
    for (char ch = read_char(); ch > ' '; ch = read_char()) {
        *s ++ = ch;
    }
    return s - s0;
}

const int MAX_N = 100 + 5;
const int MAX_M = 400 + 5;
const int P = 1000000007;

int T, N;
int e[MAX_N][2][2];
int m[MAX_M][MAX_M];
char s[MAX_N];

int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        if (b & 1) c = 1ll * c * a % P;
        a = 1ll * a * a % P;
    }
    return c;
}
void init() {
    auto status = [] (int x, int u, int v) {
        return x << 2 | u << 1 | v;
    };
    int n = N - 1 << 2;
    for (int i = 0; i < n; i ++) {
        int x = i >> 2, u = i >> 1 & 1, v = i & 1;
        m[i][i] = P - N;
        if (x + u > 0) {
            m[i][status(N - 2 - x, !u, 0)] += 1;
            m[i][status(x, !u, 1)] += 1;
            if (x < N - 2) m[i][status(x + 1, u, 0)] += N - 2 - x;
            if (x > 0) m[i][status(x - 1, u, 0)] += x;
            m[i][n] = v ? P - v : 0;
        }
    }
    for (int i = 0, k; i < n; i ++) {
        for (k = i; k < n && !m[k][i]; k ++);
        if (k != i) {
            for (int j = n; j >= i; j --) {
                swap(m[i][j], m[k][j]);
            }
        }
        int t = power_mod(m[i][i], P - 2);
        for (int j = n; j >= i; j --) {
            m[i][j] = 1ll * m[i][j] * t % P;
        }
        for (k = i + 1; k < n; k ++) {
            t = P - m[k][i];
            for (int j = n; j >= i; j --) {
                m[k][j] = (m[k][j] + 1ll * t * m[i][j]) % P;
            }
        }
    }
    for (int i = n - 1; i >= 0; i --) {
        e[i >> 2][i >> 1 & 1][i & 1] = m[i][n];
        int t = P - m[i][n];
        for (int k = i - 1; k >= 0; k --) {
            m[k][n] = (m[k][n] + 1ll * t * m[k][i]) % P;
        }
    }
}
int main() {
    N = read_int(), T = read_int();
    init();
    for (int k; T --; ) {
        k = read_int() - 1, read_string(s);
        int c = 0;
        for (int i = 0; i < N; i ++) {
            c += s[i] -= '0';
        }
        long long ans = 0;
        for (int i = 0; i < N; i ++) {
            for (int j = i + 1; j < N; j ++) {
                int xi = s[i] ? N - c - !s[j] : c - s[j];
                int xj = s[j] ? N - c - !s[i] : c - s[i];
                int u = s[i] ^ s[j];
                ans += 1ll * (e[xi][u][k == j] + e[xj][u][k == i]) * (j - i);
            }
        }
        ans %= P;
        printf("%lld\n", ans);
    }
    return 0;
}