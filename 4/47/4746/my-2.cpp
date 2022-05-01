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
const int MAX_SEG = 1 << 21 | 5;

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
int mx[MAX_SEG];
struct SegmentLeaf {
    priority_queue<int> a, d;
    inline int top() {
        for (; a.size() && d.size() && a.top() == d.top(); a.pop(), d.pop());
        return a.size() ? a.top() : 0;
    }
    inline int push(int x) {
        return a.push(x), top();
    }
    inline int pop(int x) {
        return d.push(x), top();
    }
} leaf[MAX_N << 1];

#define mid (l + r >> 1)
void segment_modify(int i, int l, int r, int x, int y, int ty) {
    // if (l == 0 && r == X) printf("    segment_modify: x=%d,y=%d,ty=%d\n", x, y, ty);
    if (l == r) return mx[i] = ty ? leaf[l].push(y) : leaf[l].pop(y), (void)0;
    x <= mid ? 
    segment_modify(i << 1, l, mid, x, y, ty) : 
    segment_modify(i << 1 | 1, mid + 1, r, x, y, ty);
    mx[i] = max(mx[i << 1], mx[i << 1 | 1]);
}
// int segment_query(int i, int l, int r, int qx, int lv) {
//     printf("    segment_query: l=%d,r=%d, qx=%d,lv=%d\n", l, r, qx, lv);
//     if (l == r) return l == 0 ? -1 : max(vx[qx] - vx[l], lv - vx[qx]);
//     int lv_ = max(lv, vx[mx[i << 1]]);
//     printf("        mx[i<<1]=%d    [lv_]=%d   [right]=%d\n", mx[i << 1], lv_, vx[qx] * 2 - vx[mid]);
//     return lv_ > vx[qx] * 2 - vx[mid] ?
//     segment_query(i << 1, l, mid, qx, lv) :
//     segment_query(i << 1 | 1, mid + 1, r, qx, lv_);
// }
int segment_max(int i, int l, int r, int qr) {
    if (vx[r] <= qr) return mx[i];
    int res = segment_max(i << 1, l, mid, qr);
    if (vx[mid + 1] <= qr) res = max(res, segment_max(i << 1 | 1, mid + 1, r, qr));
    return res;
}
#undef mid

void opt_insert(int x, int c) {
    // printf("opt_insert: x=%d,c=%d\n", x, c);
    P += p[c].empty();
    if (p[c].find(x) != p[c].end()) return (void)++ p[c][x];
    p[c][x] = 1;
    auto it = p[c].find(x), it_ = it;
    int xl = it == p[c].begin() ? 0 : (-- it)->first;
    int xr = ++ it_ == p[c].end() ? X + 1 : it_->first;
    segment_modify(1, 0, X, xl, xr, 0);
    segment_modify(1, 0, X, xl, x, 1);
    segment_modify(1, 0, X, x, xr, 1);
}
void opt_erase(int x, int c) {
    // printf("opt_erase: x=%d,c=%d\n", x, c);
    if (p[c][x] > 1) return (void)-- p[c][x];
    P -= p[c].size() == 1;
    auto it = p[c].find(x), it_ = it;
    int xl = it == p[c].begin() ? 0 : (-- it)->first;
    int xr = ++ it_ == p[c].end() ? X + 1 : it_->first;
    p[c].erase(x);
    segment_modify(1, 0, X, x, xr, 0);
    segment_modify(1, 0, X, xl, x, 0);
    segment_modify(1, 0, X, xl, xr, 1);
}
int opt_query(int x) {
    // printf("opt_query:x=%d\n", x);
    // return segment_query(1, 0, X, x, 0);
    int l = 0, r = 1e9;
    while (l < r) {
        int d = l + r >> 1;
        int xl = max(vx[x] - d, 1);
        int t = segment_max(1, 0, X, xl - 1);
        // printf("l=%d,r=%d,d=%d,  xl=%d, t=%d\n", l, r, d, xl, t);
        if (vx[t] <= vx[x] + d) {
            r = d;
        } else {
            l = d + 1;
        }
    }
    return l == 1e9 ? -1 : l;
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

    vx[X + 1] = 2.001e9;
    for (int c = 1; c <= K; c ++) {
        p[c][0] = 1;
        segment_modify(1, 0, X, 0, X + 1, 1);
    }
    for (int i = 1, j = 1; i <= Q; i ++) {
        for (; j <= N << 1 && a[j].t <= b[i].t; j ++) {
            (a[j].d == 1 ? opt_insert : opt_erase)(a[j].x, a[j].c);
        }
        ans[b[i].id] = opt_query(b[i].x);
    }
    for (int i = 1; i <= Q; i ++) {
        printf("%d\n", ans[i]);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}