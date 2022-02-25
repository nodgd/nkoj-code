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

typedef long long i64;
const int MAX_N = 300000 + 5;
const i64 INF64 = 1e18;

int N, K, Q, M;
i64 a[MAX_N], as[MAX_N], ar[MAX_N], f[MAX_N];
struct Query {
    int s, t, sx, sy, tx, ty;
    i64 ans;
} q[MAX_N];

void solve(int xl, int xr, int yl, int yr, vector<int> &qi) {
    vector<int> ql, qr, qm;
    if (xr - xl >= yr - yl) {
        int xm = xl + xr >> 1;
        for (int i : qi) {
            if (q[i].tx < xm) ql.push_back(i);
            else if (q[i].sx > xm) qr.push_back(i);
            else qm.push_back(i);
        }
        vector<int>().swap(qi);
        for (int ym = yl, pm; ym <= yr && (pm = xm * K + ym) <= N; ym ++) {
            f[pm] = 0;
            for (int x = xm; x <= xr; x ++) {
                for (int y = x == xm ? ym + 1 : yl, p; y <= yr && (p = x * K + y) <= N; y ++) {
                    f[p] = max(f[p - 1], p < pm + K ? 0 : f[p - K] + ar[p - K]);
                }
            }
            for (int x = xm; x >= xl; x --) {
                for (int y = x == xm ? ym - 1 : yr, p; y >= yl && (p = x * K + y) >= 0; y --) {
                    f[p] = max(f[p + 1], p > pm - K ? 0 : f[p + K] + ar[p]);
                }
            }
            for (int i: qm) {
                if (q[i].s <= pm && pm <= q[i].t) {
                    q[i].ans = max(q[i].ans, f[q[i].s] + f[q[i].t]);
                }
            }
        }
        for (int x = xl; x <= xr; x ++) {
            for (int y = yl, p; y <= yr && (p = x * K + y) <= N; y ++) {
                f[p] = 0;
            }
        }
        if (xl < xm && ql.size()) solve(xl, xm - 1, yl, yr, ql);
        if (xm < xr && qr.size()) solve(xm + 1, xr, yl, yr, qr);
    } else {
        if (yl == 0 && yr == K - 1) {
            int pl = xl * K + yl, pr = min(xr * K + yr, N);
            for (int xm = xl + 1, pm; xm <= xr && (pm = xm * K + yl) <= N; xm ++) {
                f[pm] = 0;
                for (int p = pm + 1; p <= pr; p ++) {
                    f[p] = max(f[p - 1], p < pm + K ? 0 : f[p - K] + ar[p - K]);
                }
                for (int p = pm - 1; p >= pl; p --) {
                    f[p] = max(f[p + 1], p > pm - K ? 0 : f[p + K] + ar[p]);
                }
                for (int i: qi) {
                    if (q[i].s <= pm && q[i].t >= pm) {
                        q[i].ans = max(q[i].ans, f[q[i].s] + f[q[i].t]);
                    }
                }
            }
            for (int p = pl; p <= pr; p ++) f[p] = 0;
        }
        int ym = yl + yr >> 1;
        for (int i: qi) {
            if (max(q[i].sy, q[i].ty) < ym) ql.push_back(i);
            else if (min(q[i].sy, q[i].ty) > ym) qr.push_back(i);
            else qm.push_back(i);
        }
        vector<int>().swap(qi);
        for (int xm = xl, pm; xm <= xr && (pm = xm * K + ym) <= N; xm ++) {
            f[pm] = 0;
            for (int x = xm; x <= xr; x ++) {
                for (int y = x == xm ? ym + 1 : ym, p; y <= yr && (p = x * K + y) <= N; y ++) {
                    f[p] = max(f[p - 1], p < pm + K ? 0 : f[p - K] + ar[p - K]);
                }
            }
            for (int x = xm; x >= xl; x --) {
                for (int y = x == xm ? ym - 1 : ym, p; y >= yl && (p = x * K + y) >= 0; y --) {
                    f[p] = max(f[p + 1], p > pm - K ? 0 : f[p + K] + ar[p]);
                }
            }
            for (int i: qm) {
                if (q[i].sx <= xm && q[i].sy <= ym && q[i].tx >= xm && q[i].ty >= ym) {
                    q[i].ans = max(q[i].ans, f[q[i].s] + f[q[i].t]);
                }
            }
            for (int y = ym, p; y <= yr && (p <= xm * K + y) <= N; y ++) f[p] = 0;
        }
        for (int x = xl; x <= xr; x ++) {
            for (int y = yl, p; y <= yr && (p = x * K + y) <= N; y ++) {
                f[p] = 0;
            }
        }
        if (yl < ym && ql.size()) solve(xl, xr, yl, ym, ql);
        if (ym < yr && qr.size()) solve(xl, xr, ym, yr, qr);
    }
}

int main() {
    N = read_int(), K = read_int(), Q = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        as[i] = as[i - 1] + a[i];
        if (i >= K) ar[i - K] = as[i] - as[i - K];
    }
    vector<int> qi;
    for (int i = 1; i <= Q; i ++) {
        int s = read_int() - 1, t = read_int();
        q[i].s = s, q[i].sx = s / K, q[i].sy = s % K;
        q[i].t = t, q[i].tx = t / K, q[i].ty = t % K;
        qi.push_back(i);
    }
    solve(0, N / K, 0, K - 1, qi);
    for (int i = 1; i <= Q; i ++) {
        printf("%lld\n", q[i].ans);
    }
    return 0;
}