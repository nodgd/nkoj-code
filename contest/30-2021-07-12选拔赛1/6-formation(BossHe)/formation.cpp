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
const int P = 1000000009;

int N, M, ans;
int fac[MAX_N], ifac[MAX_N];

int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        if (b & 1) c = 1ll * c * a % P;
        a = 1ll * a * a % P;
    }
    return c;
}
int main() {
    freopen("formation.in", "r", stdin);
    freopen("formation.out", "w", stdout);
    N = read_int(), M = read_int();
    int l = 0, r = 0;
    for (int i = 1; i <= M; i ++) {
        int a = read_int(), l_, r_;
        if (a < l) l_ = l - a;
        else if (a <= r) l_ = l + a & 1;
        else l_ = a - r;
        if (N - a < l) r_ = N - (l - N + a);
        else if (N - a <= r) r_ = N - (l - N + a & 1);
        else r_ = N - (N - a - r);
        l = l_, r = r_;
    }
    fac[0] = 1;
    for (int i = 1; i <= N; i ++) {
        fac[i] = 1ll * fac[i - 1] * i % P;
    }
    ifac[N] = power_mod(fac[N], P - 2);
    for (int i = N; i >= 1; i --) {
        ifac[i - 1] = 1ll * ifac[i] * i % P;
    }
    for (int i = l; i <= r; i += 2) {
        ans = (ans + 1ll * ifac[i] * ifac[N - i]) % P;
    }
    ans = 1ll * ans * fac[N] % P;
    printf("%d\n", ans);
    return 0;
}