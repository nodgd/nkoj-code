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

const int MAX_N = 50000 + 5;
const int MAX_E = MAX_N * 16;
const int INF32 = 1e9;

int N, E;
int Z, rz[MAX_N], b[MAX_N], bw[MAX_N];
int fath[MAX_N];

struct Point {
    int x, y, z, i;
    int xx, yy, zz, ww, j, jw;
} p[MAX_N], p_[MAX_N];
inline bool cmp_by_xx(const Point &a, const Point &b) {
    return a.xx < b.xx || a.xx == b.xx && (a.yy < b.yy || a.yy == b.yy && a.zz < b.zz);
}
inline bool cmp_by_yy(const Point &a, const Point &b) {
    return a.yy < b.yy || a.yy == b.yy && a.zz < b.zz;
}

struct Edge {
    int x, y, z;
} e[MAX_E];
bool cmp_by_z(const Edge &a, const Edge &b) {
    return a.z < b.z;
}

void bit__clear_all() {
    for (int j = 1; j <= Z; j ++) {
        b[j] = 0, bw[j] = -INF32;
    }
}
void bit__insert(int i) {
    int ii = p[i].i, ww = p[i].ww;
    for (int j = p[i].zz; j <= Z; j += j & -j) {
        if (!b[j] || bw[j] < ww) {
            b[j] = ii, bw[j] = ww;
        }
    }
}
void bit__query(int i) {
    int &jj = p[i].j, &jw = p[i].jw;
    for (int j = p[i].zz; j >= 1; j -= j & -j) {
        if (b[j] && (!jj || jw < bw[j])) {
            jj = b[j], jw = bw[j];
        }
    }
}
void bit__clear(int i) {
    for (int j = p[i].zz; j <= Z; j += j & -j) {
        b[j] = 0, bw[j] = -INF32;
    }
}

void cdq_solve(int L, int R) {
    if (L == R) return;
    int Mid = L + R >> 1;
    cdq_solve(L, Mid);
    cdq_solve(Mid + 1, R);
    for (int i = L, j = Mid + 1, k = L; k <= R;) {
        if (i <= Mid && (j > R || !cmp_by_yy(p[j], p[i]))) {
            bit__insert(i), p_[k ++] = p[i ++];
        } else {
            bit__query(j), p_[k ++] = p[j ++];
        }
    }
    for (int i = L; i <= Mid; i ++) {
        bit__clear(i);
    }
    for (int i = L; i <= R; i ++) {
        p[i] = p_[i];
    }
}
void gen_edge(int ty) {
    for (int i = 1; i <= N; i ++) {
        if (ty == 1) {
            p[i].xx = p[i].x - p[i].y - p[i].z;
            p[i].yy = p[i].y;
            p[i].zz = p[i].z;
        } else {
            p[i].xx = p[i].x + p[i].y - p[i].z;
            p[i].yy = p[i].y + p[i].z - p[i].x;
            p[i].zz = p[i].z + p[i].x - p[i].y;
        }
        p[i].ww = p[i].x + p[i].y + p[i].z;
        p[i].j = 0, p[i].jw = -INF32;
        rz[i] = p[i].zz;
    }
    sort(p + 1, p + 1 + N, cmp_by_xx);
    sort(rz + 1, rz + 1 + N);
    Z = unique(rz + 1, rz + 1 + N) - rz - 1;
    for (int i = 1; i <= N; i ++) {
        p[i].zz = lower_bound(rz + 1, rz + 1 + Z, p[i].zz) - rz;
    }
    bit__clear_all();
    cdq_solve(1, N);
    for (int i = 1; i <= N; i ++) {
        if (p[i].j) {
            e[++ E] = (Edge) {p[i].i, p[i].j, p[i].ww - p[i].jw};
            // printf("(%d,%d,%d)\n", e[E].x, e[E].y, e[E].z);
        }
    }
}
int get_fath(int i) {
    return i == fath[i] ? i : fath[i] = get_fath(fath[i]);
}
void kruscal() {
    sort(e + 1, e + 1 + E, cmp_by_z);
    for (int i = 1; i <= N; i ++) {
        fath[i] = i;
    }
    long long ans = 0;
    for (int i = 1, k = N; i <= E && k > 1; i ++) {
        int x = get_fath(e[i].x), y = get_fath(e[i].y);
        if (x != y) {
            ans += e[i].z;
            fath[x] = fath[y];
            k --;
        }
    }
    printf("%lld\n", ans);
}
int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        p[i].x = read_int();
        p[i].y = read_int();
        p[i].z = read_int();
        p[i].i = i;
    }
    for (int u = 0; u < 4; u ++) {
        for (int v = 0; v < 3; v ++) {
            gen_edge(1);
            for (int i = 1, t; i <= N; i ++) {  // rotate by line {x=t,y=t,z=t}
                t = p[i].x;
                p[i].x = p[i].y;
                p[i].y = p[i].z;
                p[i].z = t;
            }
        }
        gen_edge(2);
        for (int i = 1, t; i <= N; i ++) {  // rotate by line {x=0,y=0,z=t}
            t = p[i].x;
            p[i].x = -p[i].y;
            p[i].y = t;
        }
    }
    kruscal();
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}