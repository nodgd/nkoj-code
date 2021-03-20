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

typedef double f64;

const int MAX_N = 200000 + 5;
const int K = 50;

int N, Q;
int A, a[MAX_N], lg2[MAX_N];
f64 B, b[MAX_N], bs[MAX_N][K + 5];
int p[20][MAX_N];
f64 ans1, ans2, ans_bs[K + 5];

void solve(int l, int r, f64 x_) {
    if (l > r || ans1 < 1e-12) return;
    int j = lg2[r - l + 1];
    int i1 = p[j][l], i2 = p[j][r - (1 << j) + 1];
    int i = a[i1] >= a[i2] ? i1 : i2;
    if (b[i] * x_ <= 0.5) {
        for (int j = 1; j <= K; j ++) {
            ans_bs[j] += bs[r][j] - bs[l - 1][j];
        }
    } else {
        ans1 *= 1 - b[i] * x_;
        solve(l, i - 1, x_);
        solve(i + 1, r, x_);
    }
}

int main() {
    N = read_int(), Q = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        A = max(A, a[i]);
    }
    B = 1.0 / A;
    for (int i = 1; i <= N; i ++) {
        f64 t = b[i] = a[i] * B;
        p[0][i] = i;
        for (int j = 1; j <= K; j ++, t *= b[i]) {
            bs[i][j] = bs[i - 1][j] + t;
        }
    }
    for (int i = 2; i <= N; i ++) {
        lg2[i] = lg2[i >> 1] + 1;
    }
    for (int j = 1; j <= lg2[N]; j ++) {
        for (int i = 1; i <= N; i ++) {
            int x = p[j - 1][i], y = p[j - 1][i + (1 << j - 1)];
            p[j][i] = a[x] >= a[y] ? x : y;
        }
    }
    while (Q --) {
        int l = read_int(), r = read_int();
        f64 x = read_int(), x_ = 1.0 / (x * B);
        ans1 = 1, ans2 = 0;
        solve(l, r, x_);
        for (int j = K; j >= 1; j --) {
            ans2 = (ans2 + ans_bs[j] / j) * x_;
        }
        printf("%.10lf\n", 1.0 - ans1 * exp(-ans2));
        for (int j = 1; j <= K; j ++) ans_bs[j] = 0;
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}