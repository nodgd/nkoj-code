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
    i64 max, min, lazy;
    int ls, rs;
    void modify(int v) {
        max += v, min += v, lazy += v;
    }
} node[MAX_SEG];

#define mid (l + r >> 1)
void segment_update(int i) {
    node[i].max = max(node[node[i].ls].max, node[node[i].rs].max) + node[i].lazy;
    node[i].min = min(node[node[i].ls].min, node[node[i].rs].min) + node[i].lazy;
}
// 将[ml, Q]全都加上mv
void segment_modify(int &i, int l, int r, int ml, int mv) {
    i = i ? i : ++ total;
    if (ml <= l) {
        return node[i].modify(mv);
    }
    if (ml <= mid) {
        segment_modify(node[i].ls, l, mid, ml, mv);
    }
    segment_modify(node[i].rs, mid + 1, r, ml, mv);
    segment_update(i);
}
// 两棵线段树对应位置相加
void segment_merge(int &i, int j, int l, int r) {
    if (!i || !j) {
        i |= j;
    } else if (l == r) {
        node[i].modify(node[j].lazy);
    } else {
        node[i].lazy += node[j].lazy;
        segment_merge(node[i].ls, node[j].ls, l, mid);
        segment_merge(node[i].rs, node[j].rs, mid + 1, r);
        segment_update(i);
    }
}
// 查询pos处的值
i64 segment_query_value(int i, int l, int r, int pos) {
    i64 tmp = node[i].lazy;
    if (!i || l == r) {
        return tmp;
    }
    if (pos <= mid) {
        tmp += segment_query_value(node[i].ls, l, mid, pos);
    } else {
        tmp += segment_query_value(node[i].rs, mid + 1, r, pos);
    }
    return tmp;
}
// 查询[ql, qr]范围内的最大值
i64 segment_query_max(int i, int l, int r, int ql, int qr) {
    i64 t0 = -INF64, t1 = -INF64;
    if (!i || ql <= l && r <= qr) {
        return node[i].max;
    }
    if (ql <= mid) {
        t0 = segment_query_max(node[i].ls, l, mid, ql, qr);
    }
    if (mid < qr) {
        t1 = segment_query_max(node[i].rs, mid + 1, r, ql, qr);
    }
    return max(t0, t1) + node[i].lazy;
}
// 查询[1, qr]范围内，最右边一个<= qv的位置和值
pair<int,i64> segment_query_left(int i, int l, int r, int qr, i64 qv) {
    auto tmp = make_pair(-1, 0ll);
    if (node[i].min > qv) {
        return tmp;
    }
    if (l == r) {
        return make_pair(l, node[i].min);
    }
    if (mid < qr) {
        tmp = segment_query_left(node[i].rs, mid + 1, r, qr, qv - node[i].lazy);
    }
    if (tmp.first == -1) {
        tmp = segment_query_left(node[i].ls, l, mid, qr, qv - node[i].lazy);
    }
    tmp.second += node[i].lazy;
    return tmp;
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
        auto a = segment_query_left(root[u], 0, Q, q.first, base); // a: 左边最近的<= base的位置
        if (a.first == -1) {
            ans[q.first] = make_pair(-1, 0);
        } else {
            i64 r_max = segment_query_max(root[u], 0, Q, a.first, q.first); // r_max: a右边的最大值
            if (a.second < base)  {
                ans[q.first] = make_pair(r_max - base, r_max - base); // 答案只可能是r_max - base
            } else {
                auto b = segment_query_left(root[u], 0, Q, a.first, a.second - 1); // b: 左边最近的< base的位置
                i64 l_max = b.first == -1 ? INF64 : 
                    segment_query_max(root[u], 0, Q, b.first, a.first); // l_max: [b, a]区间最大值，如果没有b则答案无上限
                if (l_max < r_max) {
                    ans[q.first] = make_pair(r_max - base, r_max - base); // 答案只可能是r_max - base
                } else if (l_max == INF64) {
                    ans[q.first] = make_pair(r_max - base, INF64); // 答案是区间[r_max - base, inf)
                } else {
                    ans[q.first] = make_pair(r_max - base, l_max - base); // 答案是区间[r_max - base, l_max - base]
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
            //     printf("[%lld,%lld]  ", ans[i].first, ans[i].second);
            // } else {
            //     printf("[%lld,inf]  ", ans[i].first);
            // }

            // 输出总和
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