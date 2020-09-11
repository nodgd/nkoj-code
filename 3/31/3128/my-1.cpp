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

const int MAX_N = 500 + 5;

int N;
double a[MAX_N][MAX_N], x[MAX_N];

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            double r = read_int();
            if (i != j) {
                r = 1.0 / r;
                a[i][j] += r;
                a[i][i] -= r;
            }
        }
    }
    a[1][N + 1] = 1;
    a[N][N + 1] = -1;
    for (int i = 1; i <= N; i ++) {
        int k = i;
        for (int j = i + 1; j <= N; j ++) {
            if (abs(a[k][i]) < abs(a[j][i])) {
                k = j;
            }
        }
        if (i == k) {
            for (int j = N + 1; j >= i; j --) {
                swap(a[i][j], a[k][j]);
            }
        }
        register double t = 1.0 / a[i][i];
        for (int j = N + 1; j >= i; j --) {
            a[i][j] *= t;
        }
        for (k = i + 1; k <= N; k ++) {
            if (abs(a[k][i]) > 1e-10) {
                t = a[k][i];
                register double *ak = a[k];
                register double *ai = a[i];
                for (int j = N + 1; j >= i; j --) {
                    ak[j] -= ai[j] * t;
                }
            }
        }
    }
    for (int i = N; i >= 1; i --) {
        if (abs(a[i][i]) > 1e-10) {
            x[i] = a[i][N + 1] / a[i][i];
        } else {
            x[i] = 0;
        }
        for (int k = i - 1; k >= 1; k --) {
            a[k][N + 1] -= x[i] * a[k][i];
            a[k][i] = 0;
        }
    }
    double ans = abs(x[1] - x[N]);
    printf("%.3lf\n", ans);
    return 0;
}