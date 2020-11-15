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

const int MAX_N = 100000 + 5;
const int MAX_SEG = 20000000 + 5;

int Tt, N, M, D, last_ans;
int c[MAX_N], ci[MAX_N];
int trs[MAX_N], trb[MAX_N];
int fath[MAX_N], siz[MAX_N], dep[MAX_N], son[MAX_N], anc[MAX_N];
int dfn[MAX_N][2], dfn_, id[MAX_N];
set<int> cs[MAX_N];
int root[MAX_N], total_node;
struct SegmentNode {
    int cnt, ls, rs;
} node[MAX_SEG];

void dfs_tcp_1(int u, int fa) {
    fath[u] = fa;
    siz[u] = 1;
    dep[u] = dep[fa] + 1;
    for (int v = trs[u]; v; v = trb[v]) {
        dfs_tcp_1(v, u);
        siz[u] += siz[v];
        son[u] = siz[son[u]] < siz[v] ? v : son[u];
    }
}
void dfs_tcp_2(int u, int anc_) {
    anc[u] = anc_;
    dfn[u][0] = ++ dfn_;
    id[dfn_] = u;
    if (son[u]) {
        dfs_tcp_2(son[u], anc_);
    }
    for (int v = trs[u]; v; v = trb[v]) {
        if (v != son[u]) {
            dfs_tcp_2(v, v);
        }
    }
    dfn[u][1] = dfn_;
}
inline int get_lca(int u, int v) {
    if (!u || !v) return 0;
    while (anc[u] != anc[v]) {
        if (dep[anc[u]] > dep[anc[v]]) {
            u = fath[anc[u]];
        } else {
            v = fath[anc[v]];
        }
    }
    return dep[u] < dep[v] ? u : v;
}

void segment_modify(int &i, int l, int r, int mp, int mv) {
    int j = ++ total_node;
    node[j] = node[i];
    node[i = j].cnt += mv;
    if (l == r) return;
    int mid = l + r >> 1;
    if (mp <= mid) {
        segment_modify(node[i].ls, l, mid, mp, mv);
    } else {
        segment_modify(node[i].rs, mid + 1, r, mp, mv);
    }
}
int segment_query(int i, int l, int r, int ql, int qr) {
    if (!i || ql <= l && r <= qr) {
        return node[i].cnt;
    }
    int mid = l + r >> 1, res = 0;
    if (ql <= mid) {
        res += segment_query(node[i].ls, l, mid, ql, qr);
    }
    if (mid + 1 <= qr) {
        res += segment_query(node[i].rs, mid + 1, r, ql, qr);
    }
    return res;
}

int main() {
    Tt = read_int();
    while (Tt --) {
        N = read_int();
        M = read_int();
        if (!N) break;
        for (int i = 1; i <= N; i ++) {
            c[i] = read_int();
            ci[i] = i;
        }
        for (int i = 2; i <= N; i ++) {
            int fa = read_int();
            trb[i] = trs[fa];
            trs[fa] = i;
        }
        dfs_tcp_1(1, 0);
        dfs_tcp_2(1, 1);
        sort(ci + 1, ci + 1 + N, [&] (int i, int j) {
            return dep[i] < dep[j];
        });
        D = dep[ci[N]];
        for (int ii = 1, rt = 0; ii <= N; ii ++) {
            int i = ci[ii], il = 0, ir = 0;
            if (cs[c[i]].size()) {
                auto it = cs[c[i]].upper_bound(dfn[i][0]);
                if (it != cs[c[i]].end()) ir = id[*it];
                if (it != cs[c[i]].begin()) il = id[*-- it];
            }
            cs[c[i]].insert(dfn[i][0]);
            segment_modify(rt, 1, N, dfn[i][0], 1);
            if (il || ir) {
                int k = get_lca(il, ir) ^ get_lca(il, i) ^ get_lca(i, ir);
                segment_modify(rt, 1, N, dfn[k][0], -1);
            }
            root[dep[i]] = rt;
        }
        for (int i = 1; i <= M; i ++) {
            int x = read_int() ^ last_ans;
            int d = read_int() ^ last_ans;
            d = min(D, dep[x] + d);
            last_ans = segment_query(root[d], 1, N, dfn[x][0], dfn[x][1]);
            printf("%d\n", last_ans);
        }

        for (int i = 1; i <= N; i ++) {
            trs[i] = son[i] = 0;
            cs[i].clear();
        }
        last_ans = dfn_ = total_node = 0;
    }
    return 0;
}