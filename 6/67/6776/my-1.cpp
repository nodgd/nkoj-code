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

const int MAX_N = 70000 + 5;
const int MAX_SEG = 1 << 18 | 5;

int N, M;
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
vector<int> seg[MAX_SEG];
int ans[MAX_N];
int dep[MAX_N], dfn[MAX_N][2], n, ver[MAX_N << 1];
int lg2[MAX_N << 1], mindep[20][MAX_N << 1];

void dfs_init(int u, int fa) {
    dep[u] = dep[fa] + 1;
    dfn[u][0] = ++ n, ver[n] = u;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dfs_init(v, u);
            ver[++ n] = u;
        }
    }
    dfn[u][1] = n;
}
void lca_init() {
    for (int i = 2; i <= n; i ++) {
        lg2[i] = lg2[i >> 1] + 1;
    }
    for (int i = 1; i <= n; i ++) {
        mindep[0][i] = dep[ver[i]];
    }
    for (int j = 1; j <= lg2[n]; j ++) {
        int *m0 = mindep[j - 1], *m1 = mindep[j], t = 1 << j - 1;
        for (int i = n - (1 << j) + 1; i >= 1; i --) {
            m1[i] = min(m0[i], m0[i + t]);
        }
    }
}
inline int get_dis(int u, int v) {
    if (dfn[u][0] > dfn[v][0]) swap(u, v);
    if (dfn[u][1] > dfn[v][0]) return dep[v] - dep[u];
    int l = dfn[u][1], r = dfn[v][0], j = lg2[r - l + 1];
    return dep[u] + dep[v] - 2 * min(mindep[j][l], mindep[j][r - (1 << j) + 1]);
}

int fath[MAX_N], rk[MAX_N], now_ans;
struct Path {
    int u, v, d;
    void set(int u_, int v_) {
        u = u_, v = v_;
        d = get_dis(u, v);
    }
} pth[MAX_N];
int s_top;
struct Item {
    int *p, v;
} stk[MAX_N * 6];

void unionset_init() {
    for (int i = 1; i <= N; i ++) {
        fath[i] = i;
        rk[i] = 0;
        pth[i] = (Path){i, i, 0};
    }
    now_ans = 0;
}
int get_fath(int u) {
    for (; fath[u] != u; u = fath[u]);
    return u;
}
void merge(int u, int v) {
    u = get_fath(u);
    v = get_fath(v);
    if (u == v) return;
    if (rk[u] < rk[v]) swap(u, v);
    stk[++ s_top] = (Item){&fath[v], fath[v]};
    fath[v] = u;
    if (rk[u] == rk[v]) {
        stk[++ s_top] = (Item){&rk[u], rk[u]};
        rk[u] ++;
    }
    Path p = pth[u], q;
    if (p.d < pth[v].d) p = pth[v];
    q.set(pth[u].u, pth[v].u);
    if (p.d < q.d) p = q;
    q.set(pth[u].u, pth[v].v);
    if (p.d < q.d) p = q;
    q.set(pth[u].v, pth[v].u);
    if (p.d < q.d) p = q;
    q.set(pth[u].v, pth[v].v);
    if (p.d < q.d) p = q;
    if (pth[u].d < p.d) {
        stk[++ s_top] = (Item) {&pth[u].u, pth[u].u};
        stk[++ s_top] = (Item) {&pth[u].v, pth[u].v};
        stk[++ s_top] = (Item) {&pth[u].d, pth[u].d};
        pth[u] = p;
    }
    if (now_ans < p.d) {
        stk[++ s_top] = (Item) {&now_ans, now_ans};
        now_ans = p.d;
    }
}
void rollback(int t) {
    for (; s_top > t; s_top --) {
        *stk[s_top].p = stk[s_top].v;
    }
}

#define mid (l + r >> 1)
void segment_insert(int i, int l, int r, int ml, int mr, int mj) {
    if (ml <= l && r <= mr) return seg[i].push_back(mj);
    if (ml <= mid) segment_insert(i << 1, l, mid, ml, mr, mj);
    if (mid < mr) segment_insert(i << 1 | 1, mid + 1, r, ml, mr, mj);
}
void segment_solve(int i, int l, int r) {
    int t = s_top;
    for (int j: seg[i]) merge(ey[j << 1], ey[j << 1 | 1]);
    if (l == r) {
        ans[l] = now_ans;
    } else {
        segment_solve(i << 1, l, mid);
        segment_solve(i << 1 | 1, mid + 1, r);
    }
    rollback(t);
}
#undef mid

int main() {
    N = read_int(),  M = read_int();
    for (int i = 1, j = 2; i < N; i ++) {
        int x = read_int(), y = read_int(), l = read_int(), r = read_int();
        segment_insert(1, 1, N, l, r, j >> 1);
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    dfs_init(1, 0);
    lca_init();
    unionset_init();
    segment_solve(1, 1, N);
    for (int i = 1; i <= M; i ++) {
        int v = read_int();
        printf("%d\n", ans[v]);
    }
    return 0;
}