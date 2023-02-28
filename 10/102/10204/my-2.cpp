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

char wb[BUFFER_SIZE], *wp = wb;
inline void write_flush() {
    fwrite(wb, 1, wp - wb, stdout);
    wp = wb;
}
inline void write_char(char c) {
    *wp ++ = c;
    if (wp == wb + BUFFER_SIZE) {
        write_flush();
    }
}
inline void write_int(int x) {
    if (x == 0) {
        write_char('0');
    } else if (x < 0) {
        write_char('-');
        x = -x;
    }
    static char b[32], i;
    for (i = 1; x; i ++) {
        b[i] = x % 10 + '0';
        x /= 10;
    }
    for (i --; i; i --) {
        write_char(b[i]);
    }
}

const int MAX_N = 500 + 5;
const int MAX_Q = 300000 + 5;
const int INF32 = 1e9;

inline int max(int a, int b, int c) {
    a = a < b ? b : a;
    a = a < c ? c : a;
    return a;
}
inline int max(int a, int b, int c, int d) {
    a = a < b ? b : a;
    a = a < c ? c : a;
    a = a < d ? d : a;
    return a;
}
inline void umin(int &a, int b) {
    a = a > b ? b : a;
}
inline void umax(int &a, int b) {
    a = a < b ? b : a;
}

int N, Q;
int au[MAX_N], av[MAX_N], aw[MAX_N][MAX_N];
int qid[MAX_Q], qid_[MAX_Q];
struct Query {
    int a, b, c, d, ans;
} qry[MAX_Q];

void solve(int xl, int xr, int yl, int yr, int ql, int qr) {
    static int pl[MAX_N], pr[MAX_N];
    static int fo[MAX_N][MAX_N], fu[MAX_N][MAX_N], fv[MAX_N][MAX_N];
    static int go[MAX_N][MAX_N], gu[MAX_N][MAX_N], gv[MAX_N][MAX_N];
    if (xl > xr || yl > yr || ql > qr) return;
    auto dp_forward = [] (int xl, int xr, int yl, int yr, int ty) {
        for (int x = xl; x <= xr; x ++) {
            for (int y = yl; y <= yr; y ++) {
                fo[x][y] = max(
                    x > xl ? max(fo[x - 1][y], fu[x - 1][y]) : -INF32,
                    y > yl ? max(fo[x][y - 1], fv[x][y - 1]) : -INF32
                );
                fu[x][y] = max(
                    fo[x][y] - au[x],
                    y > yl ? max(
                        fu[x][y - 1],
                        fu[x][y - 1] + aw[x][y - 1] - av[y - 1],
                        fv[x][y - 1] + aw[x][y - 1] - au[x]
                    ) : -INF32
                );
                fv[x][y] = max(
                    fo[x][y] - av[y],
                    x > xl ? max(
                        fv[x - 1][y],
                        fv[x - 1][y] + aw[x - 1][y] - au[x - 1],
                        fu[x - 1][y] + aw[x - 1][y] - av[y]
                    ): -INF32
                );
                if (x == xl && y == yl) {
                    (ty == 1 ? fv[x][y] : fu[x][y]) = 0;
                }
            }
        }
    };
    auto dp_backward = [] (int xl, int xr, int yl, int yr, int ty) {
        for (int x = xr; x >= xl; x --) {
            for (int y = yr; y >= yl; y --) {
                gu[x][y] = max(
                    x < xr ? max(
                        go[x + 1][y],
                        gv[x + 1][y] + aw[x][y] - av[y]
                    ) : -INF32,
                    y < yr ? max(
                        gu[x][y + 1],
                        gu[x][y + 1] + aw[x][y] - av[y]
                    ) : -INF32
                );
                gv[x][y] = max(
                    y < yr ? max(
                        go[x][y + 1],
                        gu[x][y + 1] + aw[x][y] - au[x]
                    ) : -INF32,
                    x < xr ? max(
                        gv[x + 1][y],
                        gv[x + 1][y] + aw[x][y] - au[x]
                    ) : -INF32
                );
                if (x == xr && y == yr) {
                    (ty == 1 ? gv[x][y] : gu[x][y]) = 0;
                }
                go[x][y] = max(
                    x < xr ? go[x + 1][y] : -INF32,
                    y < yr ? go[x][y + 1] : -INF32,
                    gu[x][y] - au[x],
                    gv[x][y] - av[y]
                );
            }
        }
    };
    int qml = ql, qmr = qr;
    if (xr - xl >= yr - yl) {
        int xm = xl + xr >> 1;
        for (int i = ql; i <= qr; i ++) {
            if (qry[qid[i]].b < xm) qid_[qml ++] = qid[i];
            if (qry[qid[i]].a > xm) qid_[qmr --] = qid[i];
        }
        for (int y = yl; y <= yr; y ++) {
            pl[y] = pr[y] = xm;
        }
        for (int i = ql, j = qml; i <= qr; i ++) {
            int a = qry[qid[i]].a, b = qry[qid[i]].b;
            int c = qry[qid[i]].c, d = qry[qid[i]].d;
            if (a <= xm && xm <= b) {
                qid_[j ++] = qid[i];
                umin(pl[c], a);
                umax(pr[d], b);
            }
        }
        for (int i = ql; i <= qr; i ++) {
            qid[i] = qid_[i];
        }
        for (int y = yl + 1; y <= yr; y ++) {
            umin(pl[y], pl[y - 1]);
        }
        for (int y = yr - 1; y >= yl; y --) {
            umax(pr[y], pr[y + 1]);
        }
        if (qml <= qmr) {
            for (int ym = yl; ym <= yr; ym ++) {
                dp_forward(xm, pr[ym], ym, yr, 1);
                dp_backward(pl[ym], xm, yl, ym, 1);
                for (int i = qml; i <= qmr; i ++) {
                    int a = qry[qid[i]].a, b = qry[qid[i]].b;
                    int c = qry[qid[i]].c, d = qry[qid[i]].d;
                    if (ym < c || d < ym) continue;
                    int g = go[a][c], f = max(
                        fo[b][d], fu[b][d], fv[b][d],
                        max(
                            fu[b][d] + aw[b][d] - av[d],
                            fv[b][d] + aw[b][d] - au[b]
                        )
                    );
                    umax(qry[qid[i]].ans, f + g);
                }
            }
        }
        solve(xl, xm - 1, yl, yr, ql, qml - 1);
        solve(xm + 1, xr, yl, yr, qmr + 1, qr);
    } else {
        int ym = yl + yr >> 1;
        for (int i = ql; i <= qr; i ++) {
            if (qry[qid[i]].d < ym) qid_[qml ++] = qid[i];
            if (qry[qid[i]].c > ym) qid_[qmr --] = qid[i];
        }
        for (int x = xl; x <= xr; x ++) {
            pl[x] = pr[x] = ym;
        }
        for (int i = ql, j = qml; i <= qr; i ++) {
            int a = qry[qid[i]].a, b = qry[qid[i]].b;
            int c = qry[qid[i]].c, d = qry[qid[i]].d;
            if (c <= ym && ym <= d) {
                qid_[j ++] = qid[i];
                umin(pl[a], c);
                umax(pr[b], d);
            }
        }
        for (int i = ql; i <= qr; i ++) {
            qid[i] = qid_[i];
        }
        for (int x = xl + 1; x <= xr; x ++) {
            umin(pl[x], pl[x - 1]);
        }
        for (int x = xr - 1; x >= xl; x --) {
            umax(pr[x], pr[x + 1]);
        }
        if (qml <= qmr) {
            for (int xm = xl; xm <= xr; xm ++) {
                dp_forward(xm, xr, ym, pr[xm], 2);
                dp_backward(xl, xm, pl[xm], ym, 2);
                for (int i = qml; i <= qmr; i ++) {
                    int a = qry[qid[i]].a, b = qry[qid[i]].b;
                    int c = qry[qid[i]].c, d = qry[qid[i]].d;
                    if (xm < a || b < xm) continue;
                    int g = go[a][c], f = max(
                        fo[b][d], fu[b][d], fv[b][d],
                        max(
                            fu[b][d] + aw[b][d] - av[d],
                            fv[b][d] + aw[b][d] - au[b]
                        )
                    );
                    umax(qry[qid[i]].ans, f + g);
                }
            }
        }
        solve(xl, xr, yl, ym - 1, ql, qml - 1);
        solve(xl, xr, ym + 1, yr, qmr + 1, qr);
    }
}

int main() {
    N = read_int(), Q = read_int();
    for (int i = 1; i <= N; i ++) {
        au[i] = read_int();
    }
    for (int j = 1; j <= N; j ++) {
        av[j] = read_int();
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            aw[i][j] = read_int();
        }
    }
    for (int i = 1; i <= Q; i ++) {
        qry[i].a = read_int();
        qry[i].b = read_int();
        qry[i].c = read_int();
        qry[i].d = read_int();
        qid[i] = i;
    }
    solve(1, N, 1, N, 1, Q);
    for (int i = 1; i <= Q; i ++) {
        write_int(qry[i].ans), write_char('\n');
    }
    write_flush();
    return 0;
}