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
inline int read_string(char* s) {
    char* s0 = s;
    for (char ch = read_char(); ch > ' '; ch = read_char()) {
        *s ++ = ch;
    }
    return s - s0;
}

const int MAX_N = 500000 + 5;
const i64 INF64 = 1.1e18;

i64 W;
int T, N;
char s[MAX_N];

int fail[MAX_N], M;
struct Array {
    int a, b, d;
} m[30];

int n, qh, qt;
struct Node {
    int j;
    i64 f;
} q[MAX_N << 1];
i64 f[MAX_N], f_[MAX_N], ans;

void get_border() {
    for (int i = 2, j = 0; i <= N; i ++) {
        for (; j && s[i] != s[j + 1]; j = fail[j]);
        fail[i] = j += s[i] == s[j + 1];
    }
    M = 0;
    for (int i = fail[N], j; i; i = fail[j]) {
        for (j = i; j - fail[j] == i - fail[i]; j = fail[j]);
        m[++ M] = (Array) {N - i, N - j, i - fail[i]};
    }
}

inline void umin(i64 &a, i64 b) {
    a = a > b ? b : a;
}
inline int gcd(int a, int b) {
    for (int t; b; t = a, a = b, b = t % a);
    return a;
}
void dp(int a, int b, int d) {
    for (int i = 0; i < a; i ++) f_[i] = INF64;
    for (int i = 0; i < n; i ++) umin(f_[f[i] % a], f[i]);
    for (int i = 0; i < a; i ++) f[i] = f_[i];
    for (int i0 = 0, g = gcd(a, n), ag = a / g, na = n % a; i0 < g; i0 ++) {
        i64 t = f[i0];
        for (int j = 0, i = i0; j < ag << 1; j ++, i += na, i -= i >= a ? a : 0, t += n) {
            umin(f[i], t), umin(t, f[i]);
        }
    }
    n = a;
    for (int i0 = 0, g = gcd(a, d), ag = a / g, da = d % a, c = (b - a) / d; i0 < g; i0 ++) {
        qh = qt = 0;
        for (int j = 0, i = i0; j < ag << 1; j ++, i += da, i -= i >= a ? a : 0) {
            for (; qh != qt && j - q[qh].j > c; qh ++);
            if (qh != qt) umin(f[i], q[qh].f + a + 1ll * j * d);
            i64 t = f[i] - 1ll * j * d;
            for (; qh != qt && q[qt - 1].f > t; qt --);
            q[qt ++] = (Node) {j, t};
        }
    }
}

int main() {
    for (T = read_int(); T --; ) {
        N = read_int(), W = read_int();
        read_string(s + 1);
        if (W < N) {
            printf("0\n"); 
            continue;
        }
        get_border();
        n = N, f[0] = 0;
        for (int i = 1; i < N; i ++) f[i] = INF64;
        for (int i = 1; i <= M; i ++) dp(m[i].a, m[i].b, m[i].d);
        W = W - N, ans = 0;
        for (int i = 0; i < n; i ++) ans += W >= f[i] ? (W - f[i]) / n + 1 : 0;
        printf("%lld\n", ans);
    }
    return 0;
}