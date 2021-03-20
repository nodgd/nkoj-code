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
const int INF32 = 1e9;

int N, Q;
int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
int fath[MAX_N], siz[MAX_N], dep[MAX_N], anc[MAX_N], son[MAX_N];
int dfn[MAX_N], dfn_, id[MAX_N];

int f_i[MAX_N], f_s[MAX_N], f_o[MAX_N];
int lg2[MAX_N], f_t[20][MAX_N];
int LG, g[MAX_N][20], g_u[MAX_N][20], g_d[MAX_N][20];

void dfs_tcp_1(int u, int fa) {
    siz[u] = 1, fath[u] = fa, dep[u] = dep[fa] + 1;
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fa) {
            dfs_tcp_1(v, u);
            siz[u] += siz[v];
            son[u] = siz[son[u]] < siz[v] ? v : son[u];
            if (f_i[u] <= f_i[v]) {
                f_i[u] = f_i[v] + 1;
                f_s[u] = v;
            }
        }
    }
}
void dfs_tcp_2(int u, int anc_) {
    anc[u] = anc_;
    id[dfn[u] = ++ dfn_] = u;
    if (son[u]) {
        dfs_tcp_2(son[u], anc_);
    }
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fath[u] && v != son[u]) {
            dfs_tcp_2(v, v);
        }
    }
}
void dfs_dp_out(int u) {
    g[u][0] = fath[u];
    g_u[u][0] = g_d[u][0] = f_o[u];
    for (int j = 1, jr = lg2[dep[u]]; j <= jr; j ++) {
        int v = g[u][j - 1], t = 1 << j - 1;
        g[u][j] = g[v][j - 1];
        g_u[u][j] = max(g_u[u][j - 1] + t, g_u[v][j - 1]);
        g_d[u][j] = max(g_d[u][j - 1], g_d[v][j - 1] + t);
    }
    int smf = 0;
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fath[u] && v != f_s[u]) {
            smf = max(smf, f_i[v] + 1);
            f_o[v] = f_i[u];
            dfs_dp_out(v);
        }
    }
    if (f_s[u]) {
        f_o[f_s[u]] = smf;
        dfs_dp_out(f_s[u]);
    }
}
inline int f_t_query(int l, int r) {
    if (l > r) return -INF32;
    int j = lg2[r - l + 1];
    return max(f_t[j][l], f_t[j][r - (1 << j) + 1]);
}

int K, p[MAX_N], vis[MAX_N], ans;
vector<int> trs[MAX_N], st;
int vf_i[MAX_N], vf_s[MAX_N], vf_o[MAX_N];

inline bool cmp_by_dfn(int i, int j) {
    return dfn[i] < dfn[j];
}
inline int get_lca(int i, int j) {
    while (anc[i] != anc[j]) {
        if (dep[anc[i]] > dep[anc[j]]) {
            i = fath[anc[i]];
        } else {
            j = fath[anc[j]];
        }
    }
    return dep[i] < dep[j] ? i : j;
}
inline int jump_below(int u, int v) {
    for (; anc[u] != anc[v]; u = fath[anc[u]]) {
        if (v == fath[anc[u]]) {
            return anc[u];
        }
    }
    return son[v];
}
int jump_calcul_down(int u, int h) {
    int res = -INF32;
    for (int j = lg2[h], jh = 0; j >= 0; jh += h & 1 << j, j --) {
        if (h >> j & 1) {
            res = max(res, g_d[u][j] + jh);
        }
    }
    return res;
}
int jump_calcul_up(int u, int h) {
    int res = -INF32;
    for (int j = lg2[h]; j >= 0; j --) {
        if (h >> j & 1) {
            h -= 1 << j;
            res = max(res, g_u[u][j] + h);
        }
    }
    return res;
}
void vdfs_dp_1(int u) {
    vf_i[u] = vis[u] ? 0 : INF32;
    for (int j = 0; j < (int) trs[u].size(); j ++) {
        int v = trs[u][j];
        vdfs_dp_1(v);
        int tmp = vf_i[v] + dep[v] - dep[u];
        if (vf_i[u] > tmp) {
            vf_i[u] = tmp, vf_s[u] = v;
        }
    }
}
void vdfs_dp_2(int u) {
    int tmp = min(vf_o[u], vf_i[u]);
    for (int j = 0; j < (int) trs[u].size(); j ++) {
        int v = trs[u][j];
        if (v == vf_s[u]) continue;
        tmp = min(tmp, vf_i[v] + dep[v] - dep[u]);
        vf_o[v] = tmp + dep[v] - dep[u];
        vdfs_dp_2(v);
    }
    if (vf_s[u]) {
        vf_o[vf_s[u]] = tmp + dep[vf_s[u]] - dep[u];
        vdfs_dp_2(vf_s[u]);
    }
}

int main() {
    N = read_int();
    Q = read_int();
    for (int i = 1, j = 1; i <= N; i ++) {
        int x = read_int(), y = read_int();
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    dfs_tcp_1(1, 0);
    dfs_tcp_2(1, 1);
    for (int i = 2; i <= N; i ++) lg2[i] = lg2[i >> 1] + 1;
    for (int i = 1; i <= N; i ++) f_t[0][i] = f_i[id[i]];
    for (int j = 1; j <= lg2[N]; j ++) {
        for (int i = 1; i + (1 << j) - 1 <= N; i ++) {
            f_t[j][i] = max(f_t[j - 1][i], f_t[j - 1][i + (1 << j - 1)]);
        }
    }
    dfs_dp_out(1);
    for (int _ = 1; _ <= Q; _ ++) {
        K = read_int();
        for (int i = 1; i <= K; i ++) vis[p[i] = read_int()] = 1;
        sort(p + 1, p + 1 + K, cmp_by_dfn);
        for (int i = 1, k = K; i < k; i ++) p[++ K] = get_lca(p[i], p[i + 1]);
        sort(p + 1, p + 1 + K, cmp_by_dfn);
        K = unique(p + 1, p + 1 + K) - p - 1;
        for (int i = 1; i <= K; i ++) {
            for (; st.size() && dfn[st.back()] + siz[st.size()] <= dfn[p[i]]; st.pop_back());
            if (st.size()) trs[st.back()].push_back(p[i]);
        }
        vdfs_dp_1(p[1]);
        vf_o[p[1]] = INF32;
        vdfs_dp_2(p[1]);
        ans = jump_calcul_down(p[1], dep[p[1]]) + vf_i[p[1]];
        for (int i = 1; i <= K; i ++) {
            int u = p[i], l = dfn[u], vfu = min(vf_i[u], vf_o[u]);
            for (int j = 0; j < (int) trs[u].size(); j ++) {
                int v = trs[u][j], vv = jump_below(v, u);
                int t = f_t_query(l, dfn[vv] - 1);
                ans = max(ans, t + vfu);
                l = dfn[vv] + siz[vv];
                int vfv = min(vf_i[v], vf_o[v]);
                int vhd = (vfu + dep[v] - dep[u] - vfv) >> 1;
                int vhu = dep[v] - dep[u] - vhd;
                t = jump_calcul_down(v, vhd);
                ans = max(ans, t + vfv);
                t = jump_calcul_up(v, vhu);
                ans = max(ans, t + vfu);
            }
            if (l < dfn[u] + siz[u]) {
                int t = f_t_query(l, dfn[u] + siz[u] - 1);
                ans = max(ans, t + vfu);
            }
        }
        printf("%d\n", ans);
        for (int i = 1; i <= K; i ++) {
            trs[p[i]].clear();
            vis[p[i]] = 0, p[i] = 0;
        }
        st.clear(), K = 0;
    }
    return 0;
}