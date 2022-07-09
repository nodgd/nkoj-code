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

const int MAX_N = 50 + 5;
const int MAX_M = 100 + 5;
const int MAX_T = 20000 + 5;
const int MAX_FFT = 1 << 16 | 5;
const f64 PI = acos(-1);
const int INF32 = 1e9;
const f64 INF = 1e100;

struct c64 {
    f64 re, im;
    c64(f64 r, f64 i) : re(r), im(i) {
    }
    c64 operator + (const c64 &t) const {
        return c64(re + t.re, im + t.im);
    }
    c64 operator - (const c64 &t) const {
        return c64(re - t.re, im - t.im);
    }
    c64 operator * (const c64 &t) const {
        return c64(re * t.re - im * t.im, re * t.im + im * t.re);
    }
};
void fft(c64 a[], int n, int ty) {
    for (int i = 0, j = 0; i < n; i ++) {
        if (i < j) swap(a[i], a[j]);
        for (int k = n >> 1; (j ^= k) < k; k >>= 1);
    }
    static c64 w[MAX_FFT];
    w[0] = c64(1, 0);
    for (int m = 1; m < n; m <<= 1) {
        c64 wm = c64(cos(PI / m), ty * sin(PI / m));
        for (int i = m - 2; i >= 0; i -= 2) {
            w[i + 1] = (w[i] = w[i >> 1]) * wm;
        }
        for (int k = 0; k < n; k += m << 1) {
            for (int i = k; i < k + m; i ++) {
                c64 t0 = a[i], t1 = a[i + m] * w[i - k];
                a[i] = t0 + t1, a[i + m] = t0 - t1;
            }
        }
    }
    if (ty == 1) return;
    f64 t = 1.0 / n;
    for (int i = 0; i < n; i ++) {
        a[i].re *= t, a[i].im *= t;
    }
}

int N, M, T, X;
struct Edge {
    int x, y, z, next;
    f64 p[MAX_T];
} e[MAX_M];
int elast[MAX_N], dis[MAX_N];
f64 fv[MAX_N][MAX_T], fe[MAX_M][MAX_T];

void init_dis() {
    for (int i = 1; i <= N; i ++) {
        dis[i] = INF32;
    }
    dis[N] = 0;
    for (int i = 1; i < N; i ++) {
        if (dis[e[i].x] > dis[e[i].y] + e[i].z) {
            dis[e[i].x] = dis[e[i].y] + e[i].z;
        }
    }
}
inline void umin(u64 &a, u64 b) {
    a = a > b ? b : a;
}
void conq_solve(int tl, int tr) {
    if (tr - tl <= 20) {
        for (int t = tl; t <= tr; t ++) {
            for (int i = 1; i <= M; i ++) {
                umin(fv[e[i].x][t], fe[i][t] + e[i].z);
            }
            for (int i = 1; i <= M; i ++) {
                for (int t_ = tl; t_ < t; t_ ++) {
                    fe[i][t] += fv[e[i].y][t_] * p[i][t - t_];
                }
            }
        }
    } else {
        int tm = tl + tr >> 1;
        conq_solve(tl, tm);
        




        conq_solve(tm + 1, tr);
    }
}
int main() {
    N = read_int(), M = read_int(), T = read_int(), X = read_int();
    for (int i = 1; i <= M; i ++) {
        e[i].x = read_int(), e[i].y = read_int(), e[i].z = read_int();
        e[i].next = elast[e[i].x], elast[e[i].x]] = i;
        for (int t = 1; t <= T; t ++) {
            e[i].p[t] = read_int() * 1e-5;
        }
    }
    init_dis();
    for (int i = 1; i <= N; i ++) {
        fv[i][0] = i < N ? dis[i] + X : 0;
        for (int t = 1; t <= T; t ++) {
            fv[i][t] = INF;
        }
    }
    for (int i = 1; i <= M; i ++) {
        f64 sp = 0, d = dis[e[i].y] + X;
        for (int t = T; t >= 1; t --) {
            fe[i][t] = sp * d;
            sp += e[i].p[t];
        }
    }
    conq_solve(0, T);







}