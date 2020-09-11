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
const int P = 1000000007;

int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
    }
    return c;
}

int N, Q, ans1, ans2;
int a[MAX_N][MAX_N], b[MAX_N][MAX_N];

int gauss() {
    int res = 1;
    for (int i = 1, k; i <= N; i ++) {
        for (k = i; k <= N && !a[k][i]; k ++);
        if (k > N) {
            return 0;
        }
        if (k != i) {
            res = P - res;
            for (int j = N; j >= i; j --) {
                swap(a[i][j], a[k][j]);
            }
        }
        res = 1ll * res * a[i][i] % P;
        int t = power_mod(a[i][i], P - 2);
        for (int j = N; j >= i; j --) {
            a[i][j] = 1ll * a[i][j] * t % P;
        }
        for (k = i + 1; k <= N; k ++) {
            if (a[k][i]) {
                t = P - a[k][i];
                for (int j = N; j >= i; j --) {
                    a[k][j] = (a[k][j] + 1ll * a[i][j] * t) % P;
                }
            }
        }
    }
    return res;
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            a[i][j] = read_int();
            b[i][j] = a[i][j];
        }
    }
    a[N][N] = b[N][N] = 0;
    ans1 = gauss();
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            a[i][j] = b[i][j];
        }
    }
    N --;
    ans2 = gauss();
    Q = read_int();
    for (int i = 1; i <= Q; i ++) {
        int x = read_int();
        x = (ans1 + 1ll * x * ans2) % P;
        printf("%d%c", x, i < Q ? ' ' : '\n');
    }
    return 0;
}