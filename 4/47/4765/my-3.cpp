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

const int MAX_N = 300000 + 5;

int N, D;
struct Circle {
    int x[2], r, i, f;
} a[MAX_N];
inline bool cmp_by_r(const Circle &a, const Circle &b) {
    return a.r > b.r || a.r == b.r && a.i < b.i;
}
inline bool cmp_by_x(int i, int j) {
    return a[i].x[D] < a[j].x[D] || a[i].x[D] == a[j].x[D] && i < j;
}
inline bool cmp_by_x_sub_r(int i, int j) {
    return a[i].x[D] - a[i].r < a[j].x[D] - a[j].r || a[i].x[D] - a[i].r == a[j].x[D] - a[j].r && i < j;
}
inline bool cmp_by_x_add_r(int i, int j) {
    return a[i].x[D] + a[i].r < a[j].x[D] + a[j].r || a[i].x[D] + a[i].r == a[j].x[D] + a[j].r && i < j;
}

int p[2][MAX_N], q[2][MAX_N];
int rs[2][20][MAX_N], ra[2][20][MAX_N];
int lgn, bs, bc[MAX_N];
int ans[MAX_N];

inline void bit__insert_erase(int i, register int d) {
    bs += d;
    for (register int j = q[D ^ 1][i]; j <= N; j += j & -j) {
        bc[j] += d;
    }
}
inline int bit__find_kth(register int k) {
    register int i = 0;
    for (register int j = 1 << lgn; j; j >>= 1) {
        if (i + j <= N && bc[i + j] < k) {
            k -= bc[i + j], i += j;
        }
    }
    return p[D ^ 1][i + 1];
}
inline void bit__find_prev_next(int i, int &il, int &ir) {
    register int k = 0;
    for (register int j = q[D ^ 1][i]; j >= 1; j -= j & -j) {
        k += bc[j];
    }
    il = k ? bit__find_kth(k) : 0;
    ir = k < bs ? bit__find_kth(k + 1) : 0;
}

void solve_sort(int d, int L, int R) {
    if (L == R){
        rs[0][d][L] = L;
        rs[1][d][L] = L;
        ra[0][d][L] = L;
        ra[1][d][L] = L;
        return;
    }
    int Mid = L + R >> 1;
    solve_sort(d + 1, L, Mid);
    solve_sort(d + 1, Mid + 1, R);
    for (D = 0; D < 2; D ++) {
        int *r0 = rs[D][d], *r1 = rs[D][d + 1];
        for (int i = L, j = Mid + 1, k = L; k <= R; ) {
            if (i <= Mid && (j > R || cmp_by_x_sub_r(r1[i], r1[j]))) {
                r0[k ++] = r1[i ++];
            } else {
                r0[k ++] = r1[j ++];
            }
        }
    }
    for (D = 0; D < 2; D ++) {
        int *r0 = ra[D][d], *r1 = ra[D][d + 1];
        for (int i = L, j = Mid + 1, k = L; k <= R; ) {
            if (i <= Mid && (j > R || cmp_by_x_add_r(r1[i], r1[j]))) {
                r0[k ++] = r1[i ++];
            } else {
                r0[k ++] = r1[j ++];
            }
        }
    }
}
inline void update(int j, int i) {
    if (i < a[j].f) {
        register long long r = a[i].r + a[j].r;
        register long long x = abs(a[i].x[0] - a[j].x[0]);
        register long long y = abs(a[i].x[1] - a[j].x[1]);
        if (x < r && y < r && x * x + y * y <= r * r) {
            a[j].f = i;
        }
    }
}
void solve_axis(int d, int L, int Mid, int R) {
    int *ts = rs[D][d + 1], *ta = ra[D][d + 1];
    int is = L, ia = L, js = Mid + 1, ja = Mid + 1, kl = 0, kr = 0;
    int isv = a[ts[is]].x[D] - a[ts[is]].r;
    int iav = a[ta[ia]].x[D] + a[ta[ia]].r;
    int jsv = a[ts[js]].x[D] - a[ts[js]].r;
    int jav = a[ta[ja]].x[D] + a[ta[ja]].r;
    while (is <= Mid || ia <= Mid || js <= R || ja <= R) {
        int mv = isv < iav ? isv : iav;
        mv = mv > jsv ? jsv : mv;
        mv = mv > jav ? jav : mv;
        if (isv == mv) {
            if (a[ts[is]].f == ts[is]) {
                bit__insert_erase(ts[is], 1);
            }
            isv = ++ is <= Mid ? a[ts[is]].x[D] - a[ts[is]].r : INT_MAX;
        } else if (jsv == mv) {
            if (L < a[ts[js]].f) {
                bit__find_prev_next(ts[js], kl, kr);
                if (kl) update(ts[js], kl);
                if (kr) update(ts[js], kr);
            }
            jsv = ++ js <= R ? a[ts[js]].x[D] - a[ts[js]].r : INT_MAX;
        } else if (jav == mv) {
            if (L < a[ta[ja]].f) {
                bit__find_prev_next(ta[ja], kl, kr);
                if (kl) update(ta[ja], kl);
                if (kr) update(ta[ja], kr);
            }
            jav = ++ ja <= R ? a[ta[ja]].x[D] + a[ta[ja]].r : INT_MAX;
        } else {
            if (a[ta[ia]].f == ta[ia]) {
                bit__insert_erase(ta[ia], -1);
            }
            iav = ++ ia <= Mid ? a[ta[ia]].x[D] + a[ta[ia]].r : INT_MAX;
        }
    }
}
void solve_main(int d, int L, int R) {
    if (L == R) return;
    int Mid = L + R >> 1;
    solve_main(d + 1, L, Mid);
    D = 0, solve_axis(d, L, Mid, R);
    D = 1, solve_axis(d, L, Mid, R);
    solve_main(d + 1, Mid + 1, R);
}

int main() {
    N = read_int();
    for (lgn = 0; 1 << lgn + 1 <= N; lgn ++);
    for (int i = 1; i <= N; i ++) {
        a[i].x[0] = read_int();
        a[i].x[1] = read_int();
        a[i].r = read_int();
        a[i].i = i;
    }
    sort(a + 1, a + N + 1, cmp_by_r);
    for (int i = 1; i <= N; i ++) {
        a[i].f = p[0][i] = p[1][i] = i;
    }
    D = 0, sort(p[0] + 1, p[0] + 1 + N, cmp_by_x);
    D = 1, sort(p[1] + 1, p[1] + 1 + N, cmp_by_x);
    for (int i = 1; i <= N; i ++) {
        q[0][p[0][i]] = q[1][p[1][i]] = i;
    }
    solve_sort(0, 1, N);
    solve_main(0, 1, N);
    for (int i = 1; i <= N; i ++) {
        ans[a[i].i] = a[a[i].f].i;
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", ans[i], i < N ? ' ' : '\n');
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}