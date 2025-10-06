#include <cstdio>
#pragma GCC optimize("Ofast,no-stack-protector,unroll-loops,fast-math")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4.1,sse4.2,avx,popcnt,tune=native")
#include <immintrin.h>
#include <emmintrin.h>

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
const int P = 1000000007;

int N, A;
int f[MAX_N], d[MAX_N], q[MAX_N], g[MAX_N];

int get_power(int a, int b) {
    static int p[33][MAX_N], pn[33];
    if (a == 0) return b == 0;
    if (a == 1) return 1;
    if (a >= 33) {
        int c = 1;
        for (; b; b >>= 1) {
            if (b & 1) c = 1ll * c * a % P;
            a = 1ll * a * a % P;
        }
        return c;
    } else {
        p[a][0] = 1;
        for (int &i = pn[a]; i < b; i ++) {
            p[a][i + 1] = 1ll * p[a][i] * a % P;
        }
        return p[a][b];
    }
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        int x = read_int();
        A = A < x ? x : A;
        f[x] ++;
    }
    for (int i = A; i >= 0; i --) {
        f[i] += f[i + 1];
        d[i] = q[i] = g[i] = 1;
    }
    int ans = 1;
    for (int i = 2; i <= A; i ++) {
        for (int j = i; j <= A; j += i) {
            g[j] = 1ll * g[j] * get_power(d[j], f[q[j]] - f[i]) % P;
            d[j] ++, q[j] = i;
        }
        g[i] = 1ll * g[i] * (get_power(d[i], f[i]) - get_power(d[i] - 1, f[i]) + P) % P;
        ans += g[i], ans -= ans >= P ? P : 0;
    }
    printf("%d\n", ans);
    return 0;
}