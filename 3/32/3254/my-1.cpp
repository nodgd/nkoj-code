//分块 O(q * sqrt(n) + q * 20 * logn)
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
const int Bs = 300;
const int MAX_BN = MAX_N / Bs + 5;

int N, Q;

int E = 1, elast[MAX_N];
struct Edge {
    int y, z, next;
} e[MAX_N << 1];
void add_edge(int x, int y, int z) {
    e[++ E].y = y;
    e[E].z = z;
    e[E].next = elast[x];
    elast[x] = E;
}

int vis[MAX_N], size[MAX_N], gc;            //求点分树 
int moth[MAX_N], dau[MAX_N], sis[MAX_N];    //点分树 
int mp[MAX_N];                              //从moth[x]走向x的第一条边的编号 
int level[MAX_N], dis[20][MAX_N];           //点分树上的深度、距离 

void dfs_find_gc(int u, int fa, int n) {
    int ms = 0;
    size[u] = 1;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (!vis[v] && v != fa) {
            dfs_find_gc(v, u, n);
            size[u] += size[v];
            ms = max(ms, size[v]);
        }
    }
    ms = max(ms, n - size[u]);
    gc = ms << 1 <= n ? u : gc;
}
void dfs_init_dis(int u, int fa, int dis_now, int d[]) {
    d[u] = dis_now;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (!vis[v] && v != fa) {
            dfs_init_dis(v, u, dis_now + e[j].z, d);
        }
    }
}
int init_conq(int u, int n, int lev) {
    dfs_find_gc(u, 0, n);
    vis[u = gc] = 1;
    level[u] = lev;
    dfs_init_dis(u, 0, 0, dis[lev]);
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (!vis[v]) {
            v = init_conq(v, size[v] < size[u] ? size[v] : n - size[u], lev + 1);
            moth[v] = u;
            mp[v] = j;
            sis[v] = dau[u];
            dau[u] = v;
        }
    }
    return u;
}

int Bn, dfn[MAX_N][2], dfn_;
int s0[MAX_N], s1[MAX_BN], s2;    //DFS序块内前缀和，整块前缀和，全部总和 

void dfs_init_dfn(int u, int fa) {
    dfn[u][0] = ++ dfn_;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fa) {
            dfs_init_dfn(v, u);
        }
    }
    dfn[u][1] = dfn_;
}
int block_prefix(int i) {
    int res = s0[i];
    i = i / Bs - 1;
    res += i >= 0 ? s1[i] : 0;
    return res;
}
void block_modify(int u, int x) {    //u节点权值 += x 
    int i = dfn[u][0];
    s2 += x;
    int jr = min((i / Bs + 1) * Bs, N + 1);
    for (int j = i; j != jr; j ++) {
        s0[j] += x;
    }
    for (int j = i / Bs; j < Bn; j ++) {
        s1[j] += x;
    }
}
int block_query(int j) {    //边j的前方的子树和 
    int x = e[j ^ 1].y, y = e[j].y;     //边x -> y，求y子树的和 
    if (dfn[x][0] < dfn[y][0]) {
        return block_prefix(dfn[y][1]) - block_prefix(dfn[y][0] - 1);
    } else {
        return block_prefix(dfn[x][0] - 1) + s2 - block_prefix(dfn[x][1]);
    }
}

i64 cost_gc[MAX_N];   //x分治块 到x 的带权距离和 
i64 cost_mo[MAX_N];   //x分治块 到moth[x] 的带权距离和 
int sum[MAX_N];             //x分治块 权值之和

void modify(int u, int x) {
    block_modify(u, x);
    for (int v = u; v; v = moth[v]) {
        cost_gc[v] += 1ll * x * dis[level[v]][u];
        if (level[v]) {
            cost_mo[v] += 1ll * x * dis[level[v] - 1][u];
        }
        sum[v] += x;
    }
}
int get_centroid() {
    int u  = gc;
    while (u) {
        bool move_flag = false;
        for (int v = dau[u]; v; v = sis[v]) {
            int s = block_query(mp[v]);
            if (s << 1 > s2) {
                u = v;
                move_flag = true;
                break;
            }
        }
        if (!move_flag) {
            break;
        }
    }
    return u;
}
i64 get_cost(int u) {
    int u0 = u;
    i64 res = cost_gc[u];
    for (int v = moth[u]; v; u = v, v = moth[v]) {
        res += cost_gc[v] - cost_mo[u] + 1ll * (sum[v] - sum[u]) * dis[level[v]][u0];
    }
    return res;
}

int main() {
    N = read_int();
    Q = read_int();
    Bn = N / Bs + 1;
    for (int i = 1; i < N; i ++) {
        int x = read_int();
        int y = read_int();
        int z = read_int();
        add_edge(x, y, z);
        add_edge(y, x, z);
    }
    gc = init_conq(1, N, 0);        //预处理点分树 
    dfs_init_dfn(1, 0);             //预处理DFS序 
    for (int i = 1; i <= Q; i ++) {
        int u = read_int();
        int x = read_int();
        modify(u, x);
        u = get_centroid();
        printf("%lld\n", get_cost(u));
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}