//回收垃圾+替罪羊树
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
typedef double f64;

const int MAX_N = 100000 + 5;
const int MAX_TREAP = 30000000 + 5;
const f64 SCAP_RATE = 0.88;

int N, ar[MAX_N];
long long lastans;
int E = 2, elast[MAX_N];
struct Edge {
    int y, z, next;
} e[MAX_N << 1];

inline void add_edge(int x, int y, int z) {
    e[E].y = y;
    e[E].z = z;
    e[E].next = elast[x];
    elast[x] = E ++;
    e[E].y = x;
    e[E].z = z;
    e[E].next = elast[y];
    elast[y] = E ++;
}

namespace LCA {
    int depth[MAX_N];
    int dis[MAX_N];
    int LOG, f[MAX_N][20];

    void init() {
        depth[1] = 1;
    }
    void add_node(int u, int fa, int dfa) {
        depth[u] = depth[fa] + 1;
        dis[u] = dis[fa] + dfa;
        f[u][0] = fa;
        for (int j = 0; j <= LOG; j ++) {
            if (f[u][j + 1] = f[f[u][j]][j]) {
                LOG = LOG <= j ? j + 1 : LOG;
            }
        }
    }
    int get_lca(int u, int v) {
        swap(u, depth[u] < depth[v] ? v : u);
        for (int j = LOG; j >= 0; j --) {
            if (depth[u] - depth[v] >= 1 << j) {
                u = f[u][j];
            }
        }
        if (u == v) {
            return u;
        }
        for (int j = LOG; j >= 0; j --) {
            if (f[u][j] != f[v][j]) {
                u = f[u][j];
                v = f[v][j];
            }
        }
        return f[u][0];
    }
    int get_dis(int u, int v) {
        int t = get_lca(u, v);
        return dis[u] + dis[v] - (dis[t] << 1);
    }
}

namespace Scapegoat {
    struct Node {
        int val, size, son[2];
    } node[MAX_TREAP];
    int garbage[MAX_TREAP >> 1], total_gar, total_node;
    int X, x[MAX_N];

    inline int new_node(int val) {
        int i = total_gar ? garbage[-- total_gar] : ++ total_node;
        node[i].val = val;
        node[i].size = 1;
        node[i].son[0] = 0;
        node[i].son[1] = 0;
        return i;
    }

    struct Scapegoat {
        int root;
        void dfs_collect(int i) {
            if (i) {
                dfs_collect(node[i].son[0]);
                x[++ X] = i;
                dfs_collect(node[i].son[1]);
            }
        }
        void rebuild(int &i, int l, int r) {
            if (l > r) {
                i = 0;
            } else {
                int mid = l + r >> 1;
                i = x[mid];
                node[i].size = r - l + 1;
                rebuild(node[i].son[0], l, mid - 1);
                rebuild(node[i].son[1], mid + 1, r);
            }
        }
        void insert(int &i, int val, bool frb) {
            if (!i) {
                i = new_node(val);
            } else {
                int c = val > node[i].val;
                bool rb = node[node[i].son[c]].size + 1 > ++ node[i].size * SCAP_RATE;
                insert(node[i].son[c], val, frb || rb);
                if (!frb && rb) {
                    X = 0, dfs_collect(i);
                    rebuild(i, 1, X);
                }
            }
        }
        void insert(int val) {
            insert(root, val, false);
        }
        int query_geq(int val) {
            int i = root, res = 0;
            while (i) {
                if (val <= node[i].val) {
                    res += node[node[i].son[1]].size + 1;
                    i = node[i].son[0];
                } else {
                    i = node[i].son[1];
                }
            }
            return res;
        }
        void destroy() {
            if (!root) {
                return;
            }
            int qhead = total_gar;
            garbage[total_gar ++] = root;
            root = 0;
            while (qhead < total_gar) {
                int i = garbage[qhead ++], j;
                if (j = node[i].son[0]) {
                    garbage[total_gar ++] = j;
                }
                if (j = node[i].son[1]) {
                    garbage[total_gar ++] = j;
                }
            }
        }
    };
}

namespace CONQ {
    int moth[MAX_N], bsize[MAX_N];
    Scapegoat::Scapegoat tr0[MAX_N], tr1[MAX_N], tr_tmp;
    int vis_, vis[MAX_N], size[MAX_N], gc;
    int X, x[MAX_N];

    void init() {
        bsize[1] = 1;
        tr0[1].insert(ar[1]);
        printf("%lld\n", lastans = 0);
    }
    
    void dfs_find_gc(int u, int fa, int n) {
        int ms = 0;
        size[u] = 1;
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (vis[v] != vis_ && v != fa) {
                dfs_find_gc(v, u, n);
                size[u] += size[v];
                ms = max(ms, size[v]);
            }
        }
        ms = max(ms, n - size[u]);
        gc = ms << 1 <= n ? u : gc;
    }
    void dfs_collect(int u, int fa, int dis) {
        x[++ X] = ar[u] - dis;
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (vis[v] != vis_ && v != fa) {
                dfs_collect(v, u, dis + e[j].z);
            }
        }
    }
    void build_conq(int u, int mo, int n) {
        gc = 0, dfs_find_gc(u, 0, n);
        vis[u = gc] = vis_;
        moth[u] = mo;
        bsize[u] = n;
        tr0[u].destroy();
        tr0[u].insert(ar[u]);
        tr1[u].destroy();
        tr1[u].root = tr_tmp.root;
        tr_tmp.root = 0;
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (vis[v] != vis_) {
                X = 0, dfs_collect(v, u, e[j].z);
                for (int i = 1; i <= X; i ++) {
                    tr0[u].insert(x[i]);
                    tr_tmp.insert(x[i]);
                }
                build_conq(v, u, size[v] < size[u] ? size[v] : n - size[u]);
            }
        }
    }
    void rebuild(int u) {
        vis_ ++;
        for (int v = moth[u]; v; vis[v] = vis_, v = moth[v]);
        tr_tmp.root = tr1[u].root;
        tr1[u].root = 0;
        build_conq(u, moth[u], bsize[u]);

    }
    void add_node(int u, int fa) {
        moth[u] = fa;
        bsize[u] = 1;
        tr0[u].insert(ar[u]);
        int bad_node = 0;
        for (int v = moth[u], w = u; v; w = v, v = moth[v]) {
            int dis_uv = LCA::get_dis(u, v);
            lastans += tr0[v].query_geq(dis_uv - ar[u]);
            lastans -= tr1[w].query_geq(dis_uv - ar[u]);
            tr0[v].insert(ar[u] - dis_uv);
            tr1[w].insert(ar[u] - dis_uv);
            if (bsize[w] > ++ bsize[v] * SCAP_RATE) {
                bad_node = v;
            }
        }
        if (bad_node) {
            rebuild(bad_node);
        }
        printf("%lld\n", lastans);
    }
}

int main() {
    read_int();
    int N_ = read_int();
    read_int();
    read_int();
    ar[1] = read_int();
    LCA::init();
    CONQ::init();
    for (N = 2; N <= N_; N ++) {
        int fa = read_int();
        fa ^= lastans % 1000000000;
        if (fa < 1 || fa >= N) {
            printf("fa=%d, Error\n");
            return -1;
        }
        int dfa = read_int();
        add_edge(fa, N, dfa);
        ar[N] = read_int();
        LCA::add_node(N, fa, dfa);
        CONQ::add_node(N, fa);
    }
    fprintf(stderr, "clock=%d, total_node=%d, total_gar=%d\n", clock(), Scapegoat::total_node, Scapegoat::total_gar);
    return 0;
}