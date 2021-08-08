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

const int MAX_N = 200 + 5;
const int P = 998244353;

int T, K;
int n1, n2, n3, n[MAX_N], m[MAX_N], ans;
int a[MAX_N][MAX_N], b[MAX_N][MAX_N], c[MAX_N][MAX_N];

int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        if (b & 1) c = 1ll * c * a % P;
        a = 1ll * a * a % P;
    }
    return c;
}
int main() {
    for (T = read_int(); T --; ) {
        K = read_int();
        for (int p = 1; p <= K; p ++) {
            n[p] = read_int();
            if (n[p] >= MAX_N || n[p] < 0) exit(0);
        }
        for (int p = 2; p <= K; p ++) m[p] = read_int();
        n1 = n2 = n[1];
        for (int i = 1; i <= n1; i ++) {
            for (int j = 1; j <= n2; j ++) {
                a[i][j] = 0;
            }
            a[i][i] = 1;
        }
        for (int p = 2; p <= K; p ++) {
            n3 = n[p];
            for (int i = 1; i <= n2; i ++) {
                for (int j = 1; j <= n3; j ++) {
                    b[i][j] = 0;
                }
            }
            for (int i = 1; i <= m[p]; i ++) {
                int u = read_int(), v = read_int();
                if (u < 1 || u > n2) exit(0);
                if (v < 1 || v > n3) exit(0);
                b[u][v] = 1;
            }
            for (int i = 1; i <= n1; i ++) {
                for (int k = 1; k <= n2; k ++) {
                    for (int j = 1; j <= n3; j ++) {
                        c[i][j] = (c[i][j] + 1ll * a[i][k] * b[k][j]) % P;
                    }
                }
            }
            for (int i = 1; i <= n1; i ++) {
                for (int j = 1; j <= n3; j ++) {
                    a[i][j] = c[i][j], c[i][j] = 0;
                }
            }
            n2 = n3;
        }
        ans = 1;
        for (int i = 1, k; i <= n1; i ++) {
            for (k = i; k <= n1 && !a[k][i]; k ++);
            if (k > n1) { ans = 0; break; }
            if (k != i) {
                for (int j = n1; j >= i; j --) swap(a[i][j], a[k][j]);
                ans = ans ? P - ans : 0;
            }
            ans = 1ll * ans * a[i][i] % P;
            int t = power_mod(a[i][i], P - 2);
            for (int j = n1; j >= i; j --) a[i][j] = 1ll * a[i][j] * t % P;
            for (k = i + 1; k <= n1; k ++) {
                t = P - a[k][i];
                for (int j = n1; j >= i; j --) {
                    a[k][j] = (a[k][j] + 1ll * t * a[i][j]) % P;
                }
            }
        }
        printf("%d\n", ans);
    }
    return 0;
}