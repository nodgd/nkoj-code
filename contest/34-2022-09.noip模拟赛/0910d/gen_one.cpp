#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand;
typedef long long i64;
const int MAX_N = 300000 + 5;

int N, Q;
int p[MAX_N];

int trs[MAX_N], trb[MAX_N];
int fath[MAX_N], siz[MAX_N], dep[MAX_N], son[MAX_N], anc[MAX_N];
int dfn[MAX_N][2], dfn_;
int root[MAX_N], total;
struct SegmentNode {
    int ls, rs;
    i64 sum;
} node[MAX_N * 80];

void dfs_tcp_1(int u, int fa) {
    fath[u] = fa, dep[u] = dep[fa] + 1, siz[u] = 1;
    for (int v = trs[u]; v; v = trb[v]) {
        dfs_tcp_1(v, u);
        siz[u] += siz[v];
        son[u] = siz[son[u]] < siz[v] ? v : son[u];
    }
}
void dfs_tcp_2(int u, int anc_) {
    anc[u] = anc_, dfn[u][0] = ++ dfn_;
    if (son[u]) dfs_tcp_2(son[u], anc_);
    for (int v = trs[u]; v; v = trb[v]) {
        if (v != son[u]) {
            dfs_tcp_2(v, v);
        }
    }
    dfn[u][1] = dfn_;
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

#define mid (l + r >> 1)
void segment_modify(int &i, int l, int r, int mp, int mv) {
    node[++ total] = node[i];
    node[i = total].sum += mv;
    if (l == r) return;
    mp <= mid ? 
    segment_modify(node[i].ls, l, mid, mp, mv) :
    segment_modify(node[i].rs, mid + 1, r, mp, mv);
}
i64 segment_query(int i, int l, int r, int ql, int qr) {
    if (!i || ql <= l && r <= qr) return node[i].sum;
    i64 res = 0;
    if (ql <= mid) res += segment_query(node[i].ls, l, mid, ql, qr);
    if (mid < qr) res += segment_query(node[i].rs, mid + 1, r, ql, qr);
    return res;
}
#undef mid
void tree_modify(int &seg_root, int u, int v, int x) {
    int w = get_lca(u, v);
    segment_modify(seg_root, 1, N, dfn[u][0], x);
    segment_modify(seg_root, 1, N, dfn[v][0], x);
    segment_modify(seg_root, 1, N, dfn[w][0], -x);
    if (fath[w]) segment_modify(seg_root, 1, N, dfn[fath[w]][0], -x);
}
i64 tree_query(int &seg_root, int u) {
    return segment_query(seg_root, 1, N, dfn[u][0], dfn[u][1]);
}

int main() {
    if (1) {
        int x = 0;
        FILE *f = fopen("gen.in", "r");
        if (f) {
            fscanf(f, "%d", &x);
            fclose(f);
        }
        f = fopen("gen.in", "w");
        fprintf(f, "%d\n", x + 1);
        fclose(f);
        Rand.seed(x);
    }

    N = 300000;
    Q = 300000;
    int X = 1e9;
    printf("%d %d\n", N, Q);
    for (int i = 1; i <= N; i ++) {
        int j = Rand() % i + 1;
        j = i;
        p[i] = p[j], p[j] = i;
    }
    for (int i = 2; i <= N; i ++) {
        int j = i >> 1;
        if (i > N * 0.2) j = i - 1;
        if (i > N * 0.5) j = i - N * 0.3;
        if (i > N * 0.8) j = i - 1 - Rand() % 10;
        j = min(max(j, 1), i - 1);
        printf("%d %d\n", p[j], p[i]);
        trb[i] = trs[j], trs[j] = i;
    }
    dfs_tcp_1(1, 0);
    dfs_tcp_2(1, 1);
    for (int i = 1; i <= Q; i ++) {
        root[i] = root[i - 1];
        int op = Rand() % 3 + 1;
        if (op == 1 || op == 2) {
            int u = Rand() % N + 1;
            int v = Rand() % N + 1;
            int x = Rand() % (X + 1);
            if (op == 2 && Rand() % 5) x >>= 1; 
            printf("%d %d %d %d\n", op, p[u], p[v], x);
            fflush(stdout);
            tree_modify(root[i], u, v, op == 1 ? x : -x);
        } else {
            int u = Rand() % N + 1;
            i64 now = tree_query(root[i], u), old = 0, y;
            for (int j = 1; j <= 5; j ++) {
                int ii = Rand() % (i + 1);
                old = tree_query(root[ii], u);
                if (old < now) break;
            }
            if (old < now) {
                y = now - old;
            } else {
                i64 Y = 0.1 * X * i;
                y = Rand() % (Y + 1);
            }
            printf("%d %d %lld\n", op, p[u], y);
            fflush(stdout);
        }
    }
    return 0;
}