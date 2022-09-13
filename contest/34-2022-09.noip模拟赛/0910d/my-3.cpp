#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline i64 read_int() {
    i64 x = 0;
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
const int MAX_SEG = MAX_N * 80;
const int P = 998244353;
const i64 INF64 = 1e18;

int N, Q;
int elast[MAX_N];
struct Edge {
    int y, next;
} e[MAX_N << 1];

// 树剖只用来求LCA
int fath[MAX_N], siz[MAX_N], dep[MAX_N], son[MAX_N], anc[MAX_N];
void dfs_tcp_1(int u, int fa) {
    fath[u] = fa, dep[u] = dep[fa] + 1, siz[u] = 1;
    for (int j = elast[u], v; j; j = e[j].next) {
        if ((v = e[j].y) != fa) {
            dfs_tcp_1(v, u);
            siz[u] += siz[v];
            son[u] = siz[son[u]] < siz[v] ? v : son[u];
        }
    }
}
void dfs_tcp_2(int u, int anc_) {
    anc[u] = anc_;
    if (son[u]) dfs_tcp_2(son[u], anc_);
    for (int j = elast[u], v; j; j = e[j].next) {
        if ((v = e[j].y) != fath[u] && v != son[u]) {
            dfs_tcp_2(v, v);
        }
    }
}
int get_lca(int u, int v) {
    while (anc[u] != anc[v]) {
        if (dep[anc[u]] > dep[anc[v]]) {
            u = fath[anc[u]];
        } else {
            v = fath[anc[v]];
        }
    }
    return dep[u] < dep[v] ? u : v;
}

vector<pair<int,int>> mdf[MAX_N];
vector<pair<int,i64>> qry[MAX_N];
pair<i64,i64> ans[MAX_N];
int root[MAX_N], total;
struct SegmentNode {
    i64 sum, lmax, lmin;
    int ls, rs;
    void modify(int v) {
        sum += v, lmax += v, lmin += v;
    }
} node[MAX_SEG];

#define mid (l + r >> 1)
void segment_update(int i) {
    int ls = node[i].ls, rs = node[i].rs;
    i64 lsum = node[ls].sum;
    node[i].sum = lsum + node[rs].sum;
    node[i].lmax = max(node[ls].lmax, lsum + node[rs].lmax);
    node[i].lmin = min(node[ls].lmin, lsum + node[rs].lmin);
}
// 在mp这里加上mv
void segment_modify(int &i, int l, int r, int mp, int mv) {
    i = i ? i : ++ total;
    if (l == r) return node[i].modify(mv);
    mp <= mid ? 
    segment_modify(node[i].ls, l, mid, mp, mv) :
    segment_modify(node[i].rs, mid + 1, r, mp, mv);
    segment_update(i);
}
// 两棵线段树对应位置相加
void segment_merge(int &i, int j, int l, int r) {
    if (!i || !j) return (void)(i |= j);
    if (l == r) return node[i].modify(node[j].sum);
    segment_merge(node[i].ls, node[j].ls, l, mid);
    segment_merge(node[i].rs, node[j].rs, mid + 1, r);
    segment_update(i);
}
// 查询pos处的前缀和
i64 segment_query_value(int i, int l, int r, int pos) {
    if (!i || l == r) return node[i].sum;
    return pos <= mid ? 
    segment_query_value(node[i].ls, l, mid, pos) :
    segment_query_value(node[i].rs, mid + 1, r, pos) + node[node[i].ls].sum;
}
// 查询[ql, qr]范围内的最大前缀和
i64 segment_query_max(int i, int l, int r, int ql, int qr) {
    if (!i || ql <= l && r <= qr) return node[i].lmax;
    i64 t0 = -INF64, t1 = -INF64;
    if (ql <= mid) t0 = segment_query_max(node[i].ls, l, mid, ql, qr);
    if (mid < qr) t1 = segment_query_max(node[i].rs, mid + 1, r, ql, qr) + node[node[i].ls].sum;
    return max(t0, t1);
}
// 查询[1, qr]范围内，最右边一个前缀和<= qv的位置(.p)、该前缀和的值(.s)、和[.p, qr]范围内的最大前缀和(.m)
struct Result {
    int p; i64 s, m;
    void upd(int p_, i64 s_) {
        p = p_, s = s_, m = m < s_ ? s_ : m;
    }
} qres, qa, qb;
void segment_query_left(int i, int l, int r, int qr, i64 qv, i64 lsum) {
    i64 lmin = lsum + node[i].lmin;
    if (lmin > qv) {
        i64 m = segment_query_max(i, l, r, l, qr);
        qres.m = max(qres.m, lsum + m);
        return;
    }
    if (l == r) return qres.upd(l, lmin);
    if (mid < qr) segment_query_left(node[i].rs, mid + 1, r, qr, qv, lsum + node[node[i].ls].sum);
    if (qres.p < 0) segment_query_left(node[i].ls, l, mid, qr, qv, lsum);
}
#undef mid

void dfs_solve(int u) {
    for (int j = elast[u], v; j; j = e[j].next) {
        if ((v = e[j].y) != fath[u]) {
            dfs_solve(v);
            segment_merge(root[u], root[v], 0, Q);
        }
    }
    for (auto &t: mdf[u]) {
        segment_modify(root[u], 0, Q, t.first, t.second);
    }
    for (auto &q: qry[u]) { // 查询: 在q.first时刻袋子剩余q.second颗糖果
        i64 base = segment_query_value(root[u], 0, Q, q.first) - q.second;
        qres = (Result) {-1, 0ll, -INF64};
        segment_query_left(root[u], 0, Q, q.first, base, 0); // qa: 左边最近的<= base的位置
        qa = qres;
        if (qa.p == -1) {
            ans[q.first] = make_pair(-1, 0);
        } else {
            if (qa.s < base)  {
                ans[q.first] = make_pair(qa.m - base, qa.m - base); // 答案只可能是r_max - base
            } else {
                qres = (Result) {-1, 0ll, -INF64};
                segment_query_left(root[u], 0, Q, qa.p, base - 1, 0); // b: 左边最近的< base的位置
                qb = qres;
                if (qb.p < 0) {
                    ans[q.first] = make_pair(qa.m - base, INF64); // 答案是区间[qa.m - base, inf)
                } else if (qb.m < qa.m) {
                    ans[q.first] = make_pair(qa.m - base, qa.m - base); // 答案只可能是qa.m - base
                } else {
                    ans[q.first] = make_pair(qa.m - base, qb.m - base); // 答案是区间[qa.m - base, qb.m - base]
                }
            }
        }
    }
}

int main() {
    N = read_int(), Q = read_int();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int(), y = read_int();
        e[j].y = y, e[j].next = elast[x], elast[x] = j ++;
        e[j].y = x, e[j].next = elast[y], elast[y] = j ++;
    }
    dfs_tcp_1(1, 0);
    dfs_tcp_2(1, 1);
    for (int i = 1; i <= Q; i ++) {
        int op = read_int();
        if (op == 1 || op == 2) {
            int u = read_int(), v = read_int(), x = read_int();
            x = op == 1 ? x : -x;
            if (dep[u] > dep[v]) swap(u, v);
            int p = get_lca(u, v);
            if (p != u) {
                mdf[u].push_back(make_pair(i, x));
                mdf[p].push_back(make_pair(i, -x));
            }
            mdf[v].push_back(make_pair(i, x));
            mdf[fath[p]].push_back(make_pair(i, -x));
        } else {
            int u = read_int();
            i64 y = read_int();
            qry[u].push_back(make_pair(i, y));
        }
        ans[i] = make_pair(-2, 0);
    }
    dfs_solve(1);
    for (int i = 1; i <= Q; i ++) {
        if (ans[i].first == -1) {
            printf("-1\n");
        } else if (ans[i].first >= 0) {
            // 输出区间形式
            // if (ans[i].second < INF64) {
            //     // if (ans[i].first != ans[i].second) printf("akioi\n");
            //     printf("[%lld,%lld]\n", ans[i].first, ans[i].second);
            // } else {
            //     printf("[%lld,inf]\n", ans[i].first);
            // }

            //输出总和
            i64 x = ans[i].first + ans[i].second;
            i64 y = ans[i].second - ans[i].first + 1;
            (x & 1 ? y : x) >>= 1;
            int s = (x % P) * (y % P) % P;
            printf("%lld\n", s);
        }
    }
    fprintf(stderr, "clock=%d total=%d\n", clock(), total);
    return 0;
}