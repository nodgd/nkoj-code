#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

/*
 * 算法1
 * 将M条路径按长度排序，枚举最长的若干条路径
 * 如果选一条边建虫洞，使最长的k条路径变短，则这条边必须在k条路径的交集上
 *     最长k条路径的交集 = 最长k-1条路径的交集 ∩ 第k长路径
 *     可以用LCA在O(logn)时间内算一次交集
 * 但是，如果每次都用LCA计算路径上的最大边，程序常数较大，很有可能会超时
 *     注意到每次求最大边的范围是逐渐缩小的
 *     将每次求解的范围存下来，倒序计算，每次暴力枚举范围增大的部分的每条边
 *     暴力枚举时用并查集路径压缩跳过已经访问过的边
 *     这样稍微快一些
 */

const int MAX_N = 300000 + 5;
const int MAX_LOG = 20;

int N, M, E, LOG;
int ey[MAX_N << 1], ez[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];//存边
int depth[MAX_N], dis[MAX_N], f[MAX_N][MAX_LOG];//倍增需要的数组
struct Path {//存一条路径，存lca是为了减少求LCA的次数
    int u, v, lca, len;
};
bool operator < (const Path &a, const Path &b) {
    return a.len < b.len;
}
Path p[MAX_N], q[MAX_N];//p是输入的M条路径，q是将路径排序后
int top[MAX_N];

void add_tree_edge(int x, int y, int z) {//新增一条边的函数，在读入时调用
    ey[++ E] = y;
    ez[E] = z;
    enext[E] = elast[x];
    elast[x] = E;
}

void dfs_init(int u, int fa, int dfa) {//预处理倍增相关的数组
    depth[u] = depth[fa] + 1;
    dis[u] = dis[fa] + dfa;
    f[u][0] = fa;
    for (int j = 1; ; j ++) {
        f[u][j] = f[f[u][j - 1]][j - 1];
        if (!f[u][j]) {
            LOG = LOG < j - 1 ? j - 1 : LOG;
            break;
        }
    }
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fa) {
            dfs_init(v, u, ez[j]);
        }
    }
}

int get_lca(int u, int v) {//倍增法求LCA
    if (depth[u] < depth[v]) {
        swap(u, v);
    }
    for (int j = LOG; j >= 0; j --) {
        if (depth[f[u][j]] >= depth[v]) {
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

void path_intersection(Path &c, const Path &a, const Path &b) {//计算路径a,b的交集，得到路径c
    int x = get_lca(a.u, b.u);
    if (depth[x] == depth[a.lca]) {
        x = get_lca(a.v, b.u);
    } else if (depth[x] < depth[a.lca]) {
        x = a.lca;
    }
    int y = get_lca(a.u, b.v);
    if (depth[y] == depth[a.lca]) {
        y = get_lca(a.v, b.v);
    } else if (depth[y] < depth[a.lca]) {
        y = a.lca;
    }
    c.u = x;
    c.v = y;
    c.lca = get_lca(x, y);
}

int get_top(int u) {//暴力枚举边的并查集
    return top[u] == u ? u : top[u] = get_top(top[u]);
}

int main() {
    //读取树，构建倍增数组
    scanf("%d%d", &N, &M);
    for (int i = 1; i < N; i ++) {
        int x, y, z;
        scanf("%d%d%d", &x, &y, &z);
        add_tree_edge(x, y, z);
        add_tree_edge(y, x, z);
    }
    dfs_init(1, 0, 0);

    //读取所有路径，求出路径lca和长度
    for (int i = 1; i <= M; i ++) {
        int u, v, lca, len;
        scanf("%d%d", &u, &v);
        lca = get_lca(u, v);
        len = dis[u] + dis[v] - dis[lca] * 2;
        p[i].u = u;
        p[i].v = v;
        p[i].lca = lca;
        p[i].len = len;
    }

    //将路径长度递增排序
    sort(p + 1, p + 1 + M);
    if (p[M].len == 0) {
        printf("0\n");
        return 0;
    }

    //求最长若干条路径p[i..M]的交集q[i]
    q[M] = p[M];
    int M0 = 1;
    for (int i = M - 1; i >= 1; i --) {
        path_intersection(q[i], q[i + 1], p[i]);
        if (q[i].u == q[i].v) {
            M0 = i + 1;
            break;
        }
    }
    
    //暴力枚举路径新增部分，算出路径上的最大边
    for (int i = 1; i <= N; i ++) {
        top[i] = i;
    }
    int max_edge = 0, ans = 999999999;
    for (int i = M0; i <= M; i ++) {
        int lca = q[i].lca;
        for (int u = get_top(q[i].u), fu; depth[u] > depth[lca]; u = get_top(fu)) {
            max_edge = max(max_edge, dis[u] - dis[fu = f[u][0]]);
        }
        for (int v = get_top(q[i].v), fv; depth[v] > depth[lca]; v = get_top(fv)) {
            max_edge = max(max_edge, dis[v] - dis[fv = f[v][0]]);
        }
        ans = min(ans, max(p[M].len - max_edge, p[i - 1].len));
    }
    printf("%d\n", ans);
    return 0;
}