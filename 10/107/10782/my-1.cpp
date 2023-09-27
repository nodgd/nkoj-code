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
const int MAX_N = 500000 + 5;
const int H = 60;

int Q, N;
int fath[MAX_N], hei[MAX_N];
f64 f[MAX_N][H + 5];

int main() {
    Q = read_int();
    f[N = 1][0] = 1;
    for (int i = 1; i <= Q; i ++) {
        int op = read_int(), x = read_int();
        if (op == 1) {
            fath[++ N] = x, f[N][0] = 1;
            f64 t = 0.5, t_;
            for (int j = 1; j <= H && x; j ++, x = fath[x]) {
                if (hei[x] < j) {
                    hei[x] = j;
                    f[x][j] = 1;
                }
                t_ = f[x][j];
                f[x][j] *= t;
                t = (f[x][j] + 1) / (t_ + 1);
            }
        } else {
            f64 ans = 0;
            for (int j = 0; j <= hei[x]; j ++) {
                ans += 1 - f[x][j];
            }
            printf("%.10lf\n", ans);
        }
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}