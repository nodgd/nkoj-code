//错误的方法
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

const int MAX_N = 100000 + 5;
const int MAX_SEG = 1 << 19 | 5;
const int INF32 = 1e6;

int N, K, T;
int elast[MAX_N], fath[MAX_N];
i64 dis0[MAX_N], ans;
int dfn[MAX_N][2], dfn_, tid[MAX_N << 1];
struct Edge {
    int y, next;
    int s, t;
} e[MAX_N << 1];

void dfs_init(int u, int fa) {
    fath[u] = fa;
    dfn[u][0] = ++ dfn_;
    tid[dfn_] = u;
    dfn[u][1] = dfn_;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fa) {
            dis0[v] = dis0[u] - INF32;
            dfs_init(v, u);
            dfn[u][1] = ++ dfn_;
            tid[dfn_] = u;
        }
    }
}

struct SegmentNode {
    i64 min, max, lm, mr, lmr, lazy;
    void modify(int v) {
        max += v;
        min += v;
        lm -= v;
        mr -= v;
        lazy += v;
    }
} node[MAX_SEG];
inline void segment_update(int i) {
    SegmentNode &a = node[i << 1];
    SegmentNode &b = node[i << 1 | 1];
    SegmentNode &c = node[i];
    c.max = max(a.max, b.max);
    c.min = min(a.min, b.min);
    c.lm = max(max(a.lm, b.lm), a.max - b.min * 2);
    c.mr = max(max(a.mr, b.mr), -a.min * 2 + b.max);
    c.lmr = max(max(a.lmr, b.lmr), max(a.lm + b.max, a.max + b.mr));
}
inline void segment_pushdown(int i) {
    i64 lz = node[i].lazy;
    node[i].lazy = 0;
    node[i << 1].modify(lz);
    node[i << 1 | 1].modify(lz);
}
void segment_build(int i, int l, int r) {
    if (l == r) {
        int u = tid[l];
        node[i].modify(dis0[u]);
    } else {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        segment_update(i);
    }
    printf("node[%d(%d,%d)]={%lld,%lld,%lld,%lld,%lld}\n",
        i, l, r,
        node[i].max, node[i].min, node[i].lm, node[i].mr, node[i].lmr
    );
}
void segment_modify(int i, int l, int r, int ml, int mr, i64 mv) {
    if (ml <= l && r <= mr) {
        node[i].modify(mv);
        return;
    }
    int mid = l + r >> 1;
    if (ml <= mid) {
        segment_modify(i << 1, l, mid, ml, mr, mv);
    }
    if (mid + 1 <= mr) {
        segment_modify(i << 1 | 1, mid + 1, r, ml, mr, mv);
    }
    segment_update(i);
}

int main() {
    N = read_int();
    K = read_int();
    for (int i = 1, j = 2; i < N; i ++) {
        int x = read_int();
        int y = read_int();
        int s = read_int();
        int t = read_int();
        e[j].y = y;
        e[j].s = s;
        e[j].t = t;
        e[j].next = elast[x];
        elast[x] = j ++;
        e[j].y = x;
        e[j].s = s;
        e[j].t = t;
        e[j].next = elast[y];
        elast[y] = j ++;
        T = T < t ? t : T;
    }
    dfs_init(1, 0);
    printf("tid=");
    for (int i = 1; i <= dfn_; i ++) {
        printf("%d%c", tid[i], i < dfn_ ? ',' : '\n');
    }
    segment_build(1, 1, dfn_);
    for (int i = 1; i <= N; i ++) {
        elast[i] = 0;
    }
    for (int i = 1, j = 2; i < N; i ++) {
        int t = e[j].t;
        e[j].next = elast[t];
        elast[t] = j;
        j += 2;
    }
    for (int t = 1; t <= T; t ++) {
        for (int j = elast[t]; j; j = e[j].next) {
            int x = e[j ^ 1].y, y = e[j].y;
            if (x == fath[y]) {
                swap(x, y);
            }
            segment_modify(1, 1, dfn_, dfn[x][0], dfn[x][1], INF32 + e[j].s);
        }
        if (t > K) {
            for (int j = elast[t - K]; j; j = e[j].next) {
                int x = e[j ^ 1].y, y = e[j].y;
                if (x == fath[y]) {
                    swap(x, y);
                }
                segment_modify(1, 1, dfn_, dfn[x][0], dfn[x][1], -INF32 - e[j].s);
            }
        }
        printf("t=%d, lmr=%lld, ans=%lld\n", t, node[1].lmr, ans);
        ans = max(ans, node[1].lmr);
    }
    printf("%lld\n", ans);
    return 0;
}