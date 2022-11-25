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

const int MAX_N = 200000 + 5;
const int INF32 = 1e9;

int N, K;
int ver[MAX_N], elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
int dep[MAX_N], dfn[MAX_N][2], dfn_, id[21][MAX_N << 1], lg2[MAX_N << 1];
int fc[MAX_N], fn[MAX_N], fp[MAX_N];

void dfs_init(int u, int fa) {
    dep[u] = dep[fa] + 1;
    id[0][dfn[u][0] = dfn[u][1] = ++ dfn_] = u;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dfs_init(v, u);
            id[0][dfn[u][1] = ++ dfn_] = u;
        }
    }
}
void lca_init() {
    for (int i = 2; i <= dfn_; i ++) {
        lg2[i] = lg2[i >> 1] + 1;
    }
    for (int j = 1; 1 << j <= dfn_; j ++) {
        int *id0 = id[j], *id1 = id[j - 1], t = 1 << j - 1;
        for (int i = dfn_ - (1 << j) + 1; i >= 1; i --) {
            id0[i] = dep[id1[i]] < dep[id1[i + t]] ? id1[i] : id1[i + t];
        }
    }
}
inline int get_lca(int u, int v) {
    if (dfn[u][0] > dfn[v][0]) swap(u, v);
    if (dfn[u][1] > dfn[v][0]) return u;
    int l = dfn[u][1], r = dfn[v][0], j = lg2[r - l + 1];
    u = id[j][l], v = id[j][r - (1 << j) + 1];
    return dep[u] < dep[v] ? u : v;
}
inline int get_dis(int u, int v) {
    if (!v) v = 1;
    int w = get_lca(u, v);
    return dep[u] + dep[v] - dep[w] * 2;
}

struct VirtualTree {
    int l, r, cost;
    int cnt, bc[MAX_N << 1], dl[MAX_N], lid[MAX_N], rid[MAX_N];
    void init() {
        l = 1, r = 0, cost = 0;
        for (int i = 0; i <= N; i ++) dl[i] = lid[i] = rid[i] = 0;
        for (int i = 1; i <= dfn_; i ++) bc[i] = 0;
        cnt = 0, lid[0] = 1, rid[1] = 0;
    }
    inline void __modify(int i, int t) {
        cnt += t;
        for (; i <= dfn_; i += i & -i) bc[i] += t;
    }
    inline int __count(int i) {
        int res = 0;
        for (; i >= 1; i -= i & -i) res += bc[i];
        return res;
    }
    inline int __kthid(int k) {
        int i = 0, j = 1 << lg2[dfn_];
        for (; j; j >>= 1) {
            if (i + j <= dfn_ && k > bc[i + j]) {
                k -= bc[i + j], i += j;
            }
        }
        return id[0][i + 1];
    }
    void push(int u) {
        __modify(dfn[u][0], 1);
        int rk = __count(dfn[u][0]);
        int ur = rk == cnt ? 0 : __kthid(rk + 1), ul = lid[ur];
        cost -= dl[ur];
        cost += dl[u] = get_dis(ul, u);
        cost += dl[ur] = get_dis(u, ur);
        rid[lid[u] = ul] = u;
        rid[lid[ur] = u] = ur;
    }
    void pop(int u) {
        int rk = __count(dfn[u][0]);
        int ul = lid[u], ur = rid[u];
        cost -= dl[u] + dl[ur];
        cost += dl[ur] = get_dis(ul, ur);
        rid[lid[ur] = ul] = ur;
        __modify(dfn[u][0], -1);
    }
    void move_to(int l_, int r_) {
        if (r < l_ || r_ < l) {
            for (; r >= l; pop(ver[r --]));
            l = l_, r = l - 1;
            for (; r < r_; push(ver[++ r]));
        } else {
            for (; l > l_; push(ver[-- l]));
            for (; r < r_; push(ver[++ r]));
            for (; l < l_; pop(ver[l ++]));
            for (; r > r_; pop(ver[r --]));
        }
    }
} vt;

void solve(int il, int ir, int jl, int jr) {
    if (il > ir) return;
    int i = il + ir >> 1;
    fn[i] = fp[i] = 0;
    auto upd = [] (int i, int j) {
        vt.move_to(j + 1, i);
        if (fn[i] < fc[j] + vt.cost) {
            fn[i] = fc[j] + vt.cost, fp[i] = j;
        }
    };
    if (abs(vt.l - jl) < abs(vt.l - min(jr + 1, i))) {
        for (int j = jl; j <= jr && j < i; j ++) {
            upd(i, j);
        }
    } else {
        for (int j = min(jr, i - 1); j >= jl; j --) {
            upd(i, j);
        }
    }
    solve(il, i - 1, jl, fp[i]);
    solve(i + 1, ir, fp[i], jr);
}
int main() {
    N = read_int(), K = read_int();
    for (int i = 1; i <= N; i ++) {
        ver[i] = read_int();
    }
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int(), y = read_int();
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    dfs_init(1, 0), lca_init(), vt.init();
    for (int i = 1; i <= N; i ++) {
        vt.push(ver[i]), fc[i] = vt.cost;
    }
    for (int k = 2; k <= K; k ++) {
        vt.init(), solve(1, N, 1, N);
        for (int i = 1; i <= N; i ++) fc[i] = fn[i];
    }
    printf("%d\n", fc[N]);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}