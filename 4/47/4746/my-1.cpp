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
const int MAX_SEG_1 = 1 << 22 | 5;
const int MAX_SEG_2 = 80000000 + 5;

int N, K, Q;
struct Event {
    int x, c, t, d;
    inline bool operator < (const Event &s) const {
        return t < s.t || t == s.t && d > s.d;
    }
} a[MAX_N << 1];
struct Query {
    int x, t, id;
    inline bool operator < (const Query &s) const {
        return t < s.t;
    }
} b[MAX_N];
int ans[MAX_N];
int X, vx[MAX_N << 1];
int T, vt[MAX_N];
int P;
map<int, int> p[MAX_N];
int root[MAX_SEG_1], total;
struct SegmentNode {
    int sum, ls, rs;
} node[MAX_SEG_2];

#define mid (l + r >> 1)
void segment_2_modify(int &i, int l, int r, int my, int md) {
    i = i ? i : ++ total, node[i].sum += md;
    if (l == r) return;
    my <= mid ?
    segment_2_modify(node[i].ls, l, mid, my, md) :
    segment_2_modify(node[i].rs , mid + 1, r, my, md);
}
void segment_1_modify(int i, int l, int r, int mx, int my, int md) {
    // if (l == 1 && r == X) printf("        mdf: mx=%d,my=%d,md=%d\n", mx, my, md);
    segment_2_modify(root[i], 1, X, my, md);
    if (l == r) return;
    mx <= mid ?
    segment_1_modify(i << 1, l, mid, mx, my, md) :
    segment_1_modify(i << 1 | 1, mid + 1, r, mx, my, md);
}
int segment_2_query(int i, int l, int r, int qy) {
    // printf("            s2q: l=%d,r=%d,qy=%d,  sum=%d\n", l, r, qy, node[i].sum);
    if (!i || r <= qy) return node[i].sum;
    return qy <= mid ?
    segment_2_query(node[i].ls, l, mid, qy) :
    node[node[i].ls].sum +
    segment_2_query(node[i].rs, mid + 1, r, qy);
}
int segment_1_left(int i, int l, int r, int qy) {
    if (l == r) return l;
    // int t = segment_2_query(root[i << 1], 1, X, qy);
    // printf("        left: l=%d,r=%d,qy=%d   s2q=%d\n", l, r, qy, t);
    return segment_2_query(root[i << 1], 1, X, qy) ?
    segment_1_left(i << 1, l, mid, qy) :
    segment_1_left(i << 1 | 1, mid + 1, r, qy);
}
int segment_1_right(int i, int l, int r, int qy) {
    if (l == r) return l;
    return segment_2_query(root[i << 1 | 1], 1, X, qy) ?
    segment_1_right(i << 1 | 1, mid + 1, r, qy) :
    segment_1_right(i << 1, l, mid, qy);
}
#undef mid

void opt_modify(int x, int cl, int cr, int d) {
    // printf("    opt_modify: x=%d,cl=%d,cr=%d,d=%d\n", x, cl, cr, d);
    segment_1_modify(1, 1, X, x, cl, d);
    if (cr < X) segment_1_modify(1, 1, X, x, cr + 1, -d);
}
void opt_insert(int x, int c) {
    // printf("opt_insert: x=%d,c=%d\n", x, c);
    // printf("    pc.size=%d\n", p[c].size());
    // fflush(stdout);
    P += p[c].empty();
    if (p[c].find(x) != p[c].end()) return (void)++ p[c][x];
    p[c][x] = 1;
    // printf("    pc.size=%d\n", p[c].size());
    // fflush(stdout);
    auto it = p[c].find(x), it_ = it;
    int xl = it == p[c].begin() ? 0 : (-- it)->first;
    int xr = ++ it_ == p[c].end() ? 0 : it_->first;
    // printf("    xl=%d,xr=%d X=%d\n", xl, xr, X);
    // fflush(stdout);
    int cu = 1, cd = X, cm = 0;
    if (xl) cu = lower_bound(vx + 1, vx + 1 + X, vx[xl] + vx[x] + 2 >> 1) - vx;
    if (xr) cd = upper_bound(vx + 1, vx + 1 + X, vx[x] + vx[xr] >> 1) - vx - 1;
    if (xl && xr) cm = upper_bound(vx + 1, vx + 1 + X, vx[xl] + vx[xr] >> 1) - vx - 1;
    if (xl && !xr) cm = X;
    if (!xl && xr) cm = 0;
    // printf("    cm=%d,cu=%d,cd=%d\n", cm, cu, cd);
    // fflush(stdout);
    if (xl && cu <= cm) opt_modify(xl, cu, cm, -1);
    // printf("    cm=%d,cu=%d,cd=%d\n", cm, cu, cd);
    // fflush(stdout);
    if (xr && cm + 1 <= cd) opt_modify(xr, cm + 1, cd, -1);
    // printf("    cm=%d,cu=%d,cd=%d\n", cm, cu, cd);
    // fflush(stdout);
    if (cu <= cd) opt_modify(x, cu, cd, 1);
    // printf("    cm=%d,cu=%d,cd=%d\n", cm, cu, cd);
    // fflush(stdout);
}
void opt_erase(int x, int c) {
    // printf("opt_erase: x=%d,c=%d\n", x, c);
    // fflush(stdout);
    if (p[c][x] > 1) return (void)-- p[c][x];
    P -= p[c].size() == 1;
    auto it = p[c].find(x), it_ = it;
    int xl = it == p[c].begin() ? 0 : (-- it)->first;
    int xr = ++ it_ == p[c].end() ? 0 : it_->first;
    p[c].erase(x);
    int cu = 1, cd = X, cm = 0;
    if (xl) cu = lower_bound(vx + 1, vx + 1 + X, vx[xl] + vx[x] + 2 >> 1) - vx;
    if (xr) cd = upper_bound(vx + 1, vx + 1 + X, vx[x] + vx[xr] >> 1) - vx - 1;
    if (xl && xr) cm = upper_bound(vx + 1, vx + 1 + X, vx[xl] + vx[xr] >> 1) - vx - 1;
    if (xl && !xr) cm = X;
    if (!xl && xr) cm = 0;
    if (xl && cu <= cm) opt_modify(xl, cu, cm, 1);
    if (xr && cm + 1 <= cd) opt_modify(xr, cm + 1, cd, 1);
    if (cu <= cd) opt_modify(x, cu, cd, -1);
}
int opt_query(int x) {
    // printf("opt_query: x=%d,P=%d\n", x, P);
    // fflush(stdout);
    if (P < K) return -1;
    int xl = segment_1_left(1, 1, X, x);
    int xr = segment_1_right(1, 1, X, x);
    // printf("    xl=%d, xr=%d\n", xl, xr);
    return max(vx[xr] - vx[x], vx[x] - vx[xl]);
}

int main() {
    N = read_int(), K = read_int(), Q = read_int();
    for (int i = 1, j = 1; i <= N; i ++) {
        int x = read_int(), c = read_int();
        int s = read_int(), t = read_int();
        a[j ++] = (Event) {x, c, s, 1};
        a[j ++] = (Event) {x, c, t + 1, -1};
        vx[++ X] = x;
    }
    for (int i = 1; i <= Q; i ++) {
        int x = read_int(), t = read_int();
        b[i] = (Query) {x, t, i};
        vx[++ X] = x;
        vt[++ T] = t;
    }

    sort(vx + 1, vx + 1 + X);
    X = unique(vx + 1, vx + 1 + X) - vx - 1;
    for (int i = 1; i <= N; i ++) {
        int x = lower_bound(vx + 1, vx + 1 + X, a[i << 1].x) - vx;
        a[i * 2 - 1].x = x, a[i * 2].x = x;
    }
    for (int i = 1; i <= Q; i ++) {
        b[i].x = lower_bound(vx + 1, vx + 1 + X, b[i].x) - vx;
    }
    sort(vt + 1, vt + 1 + T);
    T = unique(vt + 1, vt + 1 + T) - vt - 1;
    for (int i = 1; i <= N << 1; i ++) {
        a[i].t = lower_bound(vt + 1, vt + 1 + T, a[i].t) - vt;
    }
    for (int i = 1; i <= Q; i ++) {
        b[i].t = lower_bound(vt + 1, vt + 1 + T, b[i].t) - vt;
    }
    sort(a + 1, a + 1 + N + N);
    sort(b + 1, b + 1 + Q);


    // printf("vx=");
    // for (int i = 1; i <= X; i ++) printf("%d,", vx[i]);
    // printf("\n");
    // printf("vt=");
    // for (int i = 1; i <= T; i ++) printf("%d,", vt[i]);
    // printf("\n");

    // for (int i = 1; i <= N << 1; i ++) {
    //     printf("a[%d]={x=%d,c=%d,t=%d,d=%d}\n", i, a[i].x, a[i].c, a[i].t, a[i].d);
    // }
    // for (int i = 1; i <= Q; i ++) {
    //     printf("b[%d]={x=%d,t=%d}\n", i, b[i].x, b[i].t);
    // }
    for (int i = 1, j = 1; i <= Q; i ++) {
        for (; j <= N << 1 && a[j].t <= b[i].t; j ++) {
            (a[j].d == 1 ? opt_insert : opt_erase)(a[j].x, a[j].c);
            // printf("main\n");
            // fflush(stdout);
        }
        ans[b[i].id] = opt_query(b[i].x);
        // printf("i=%d,j=%d, total=%d\n", i, j, total);
        // fflush(stdout);
    }
    for (int i = 1; i <= Q; i ++) {
        printf("%d\n", ans[i]);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}