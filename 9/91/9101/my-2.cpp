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
inline f64 read_f64() {
    f64 x = 0;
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
    if (ch == '.') {
        f64 y = 0.1;
        for (ch = read_char(); ch >= '0' && ch <= '9'; ch = read_char(), y *= 0.1) {
            x += y * (ch - '0');
        }
    }
    return flag ? -x : x;
}

typedef double f64;
const int MAX_N = 80000 + 5;
const int MAX_E = MAX_N << 2;
const int MAX_Q = 300000 + 5;
const f64 EPS = 1e-8;
const f64 INF = 1e100;

int N, M, Q, E;
f64 ax[MAX_N], ay[MAX_N], at[MAX_N];
f64 bx[MAX_N], by[MAX_N], bt[MAX_N];
f64 et[MAX_E], ed[MAX_E];
function<f64(f64)> ee[MAX_E];
int ei[MAX_E << 1], ew[MAX_E];
f64 qc[MAX_Q], qt[MAX_Q];
int qf[MAX_Q], qi[MAX_Q];

void init_event() {
    ed[0] = sqrt((ax[0] - bx[0]) * (ax[0] - bx[0]) + (ay[0] - by[0]) * (ay[0] - by[0]));
    f64 tl = 0, tr;
    for (int i = 1, j = 1; i <= N || j <= M;) {
        tr = min(at[i], bt[j]);
        f64 ta = (tl - at[i - 1]) / (at[i] - at[i - 1]);
        f64 tb = (tl - bt[j - 1]) / (bt[j] - bt[j - 1]);
        f64 sx = (ax[i - 1] + (ax[i] - ax[i - 1]) * ta) - (bx[j - 1] + (bx[j] - bx[j - 1]) * tb);
        f64 sy = (ay[i - 1] + (ay[i] - ay[i - 1]) * ta) - (by[j - 1] + (by[j] - by[j - 1]) * tb);
        ta = (tr - at[i - 1]) / (at[i] - at[i - 1]);
        tb = (tr - bt[j - 1]) / (bt[j] - bt[j - 1]);
        f64 tx = (ax[i - 1] + (ax[i] - ax[i - 1]) * ta) - (bx[j - 1] + (bx[j] - bx[j - 1]) * tb);
        f64 ty = (ay[i - 1] + (ay[i] - ay[i - 1]) * ta) - (by[j - 1] + (by[j] - by[j - 1]) * tb);
        f64 ux = (tx - sx) / (tr - tl);
        f64 uy = (ty - sy) / (tr - tl);
        auto getd2 = [=] (f64 t) {
            t = (t - tl) / (tr - tl);
            f64 x = sx + (tx - sx) * t;
            f64 y = sy + (ty - sy) * t;
            return x * x + y * y;
        };
        f64 ds = sqrt(sx * sx + sy * sy);
        f64 dt = sqrt(tx * tx + ty * ty);
        if (abs(tx - sx) < EPS && abs(ty - sy) < EPS) {
        } else if (abs(sx * ty - tx * sy) < 1e-6) {
            if (sx * tx < -1e-6) {
                f64 tm = (0 - sx + 0 - sy) / (tx - sx + ty - sy);
                tm = tl + (tr - tl) * tm;
                E ++, ed[E] = 0, et[E] = tm, ee[E] = getd2;
            }
        } else {
            if (sx * (sx - tx) + sy * (sy - ty) > 1e-6 && tx * (tx - sx) + ty * (ty - sy) > 1e-6) {
                f64 st = sqrt((tx - sx) * (tx - sx) + (ty - sy) * (ty - sy));
                f64 cs = (ds * ds + st * st - dt * dt) / (2 * ds * st);
                f64 tm = tl + (ds * cs / st) * (tr - tl);
                f64 dm = sqrt(getd2(tm));
                E ++, ed[E] = dm, et[E] = tm, ee[E] = getd2;
            }
        }
        E ++, ed[E] = dt, et[E] = tr, ee[E] = getd2;
        i += at[i] == tr;
        j += bt[j] == tr;
        tl = tr;
    }
}

int main() {
    N = read_int(), M = read_int(), Q = read_int();
    ax[0] = read_f64(), ay[0] = read_f64();
    bx[0] = read_f64(), by[0] = read_f64();
    for (int i = 1; i <= N; i ++) {
        ax[i] = read_f64(), ay[i] = read_f64(), at[i] = read_f64();
    }
    for (int j = 1; j <= M; j ++) {
        bx[j] = read_f64(), by[j] = read_f64(), bt[j] = read_f64();
    }
    init_event();
    for (int i = 1; i <= Q; i ++) {
        qc[i] = read_f64(), qf[i] = read_int(), qi[i] = i;
    }
    sort(qi + 1, qi + 1 + Q, [] (int i, int j) {
        return qc[i] < qc[j];
    });
    for (int i = 1; i <= E + E; i ++) {
        ei[i] = i + 1;
    }
    sort(ei + 1, ei + 1 + E * 2, [&] (int i, int j) {
        int i_ = i & 1, j_ = j & 1;
        i >>= 1, j >>= 1;
        f64 di = i_ ? max(ed[i - 1], ed[i]) + EPS : min(ed[i - 1], ed[i]) - EPS;
        f64 dj = j_ ? max(ed[j - 1], ed[j]) + EPS : min(ed[j - 1], ed[j]) - EPS;
        return di < dj;
    });
    for (int ii = 1, jj = 1; ii <= Q; ii ++) {
        int i = qi[ii], j;
        for (; jj <= E * 2; jj ++) {
            int j_ = ei[jj] & 1;
            j = ei[jj] >> 1;
            f64 dj = j_ ? max(ed[j - 1], ed[j]) + EPS : min(ed[j - 1], ed[j]) - EPS;
            if (dj > qc[i]) break;
            j_ = 1 - 2 * j_;
            if (ed[j - 1] == ed[j]) j_ *= 200000;
            for (; j <= E; j += j & -j) ew[j] += j_;
        }
        j = 1;
        for (int s = 1 << 20, t = qf[i]; s; s >>= 1) {
            if (j - 1 + s <= E && t > ew[j - 1 + s]) {
                t -= ew[j - 1 + s], j += s;
            }
        }
        qt[i] = [&] () {
            if (j > E) return -4.66;
            f64 tl = et[j - 1], tr = et[j];
            f64 dl = ed[j - 1] * ed[j - 1], dr = ed[j] * ed[j];
            f64 cc = qc[i] * qc[i];
            if (cc < min(dl, dr) || cc > max(dl, dr)) return -4.66;
            if (abs(dr - dl) < EPS) return -2.33;
            for (int k = 1; k <= 40 && tr - tl >= EPS; k ++) {
                f64 tm = (tl + tr) * 0.5;
                f64 dm = ee[j](tm);
                if (dm == cc) tl = tr = tm, dl = dr = dm;
                else if ((dl < cc) == (dm < cc)) tl = tm, dl = dm;
                else tr = tm, dr = dm;
            }
            return (tl + tr) * 0.5;
        } ();
    }
    for (int i = 1; i <= Q; i ++) {
        printf("%.10lf\n", qt[i]);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}