/* By nodgd */
#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 50000 + 5;
const int MAX_LOG = 17;

int N;
int ey[MAX_N << 1], ez[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];    //存边
int deg[MAX_N];     //节点度数，用于判断是否是叶子节点
int top[MAX_N];     //top[u]是u节点的depth=2的祖先
int LOG, depth[MAX_N], f[MAX_N][MAX_LOG];    //倍增使用的数组
long long dis[MAX_N];   //dis[u]是从根节点到u的路径长度
int M, city[MAX_N]; //驻扎军队的城市
bool ok[MAX_N];     //二分验证时的检查点
int n, subtree[MAX_N];  //二分验证时的还没搞定的子树

void dfs_init(int u) {
    for (int j = 1; ; j ++) {
        f[u][j] = f[f[u][j - 1]][j - 1];
        if (!f[u][j]) {
            LOG = LOG < j - 1 ? j - 1 : LOG;
            break;
        }
    }
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != f[u][0]) {
            f[v][0] = u;
            depth[v] = depth[u] + 1;
            dis[v] = dis[u] + ez[j];
            top[v] = u == 1 ? v : top[u];
            dfs_init(v);
        }
    }
}

bool cmp_by_dis(int i, int j) {
    return dis[i] > dis[j];
}

/*
 * 验证T小时是否可行，贪心策略：
 * 1. T小时无法到达根节点的军队(T<=dis)，尽量朝根节点走，设立检查点；其他军队暂时闲置
 * 2. 树上DFS一次，算出每个节点的子树是否还需设立检查点
 * 3. 将T>dis的闲置军队按T-dis排序；将根节点的儿子当中，还需要设立检查点的找出来，按dis排序
 *    贪心策略：按T-dis递增枚举，如果自家子树还需要设立检查点，就安排在自家子树；
 *             否则安排到根节点的儿子当中，还需要设立检查点的dis最小的节点去
 */
void dfs_update(int u) {
    if (ok[u]) {    //如果设立了检查点，子树就不用去了，直接返回
        return;
    }
    if (deg[u] >= 2) { //如果不是叶子节点，则ok[u]=true当且仅当ok[son]全是true
        ok[u] = true;
    }
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != f[u][0]) {
            dfs_update(v);
            ok[u] &= ok[v];
        }
    }
}

bool check(long long T) {
    for (int i = 1; i <= N; i ++) {
        ok[i] = false;
    }

    //T小时无法到根的军队，尽量走，设立检查点
    for (int i = 1; i <= M; i ++) {
        if (T <= dis[city[i]]) {
            int u = city[i];
            long long t = T;
            for (int j = LOG; j >= 0; j --) {
                int v = f[u][j];
                if (depth[v] >= 2 && dis[u] - dis[v] <= t) {
                    t -= dis[u] - dis[v];
                    u = v;
                }
            }
            ok[u] = true;//设立检查点
        }
    }

    //DFS遍历，如果u的每个儿子都设立了检查点，则相当于u设立了检查点，更新ok数组
    dfs_update(1);

    //将ok=false的根节点的儿子抓出来，按dis排序
    n = 0;
    for (int j = elast[1]; j; j = enext[j]) {
        int v = ey[j];
        if (!ok[v]) {
            subtree[++ n] = v;
        }
    }
    sort(subtree + 1, subtree + 1 + n, cmp_by_dis);

    //按T-dis由小到大枚举闲置军队，如果自家子树ok=false就占自家子树，否则找找有没有能占的其他子树
    for (int i = 1; i <= M; i ++) {
        if (T > dis[city[i]]) {
            if (!ok[top[city[i]]]) {
                ok[top[city[i]]] = true;
            } else {
                for (; n >= 1 && ok[subtree[n]]; n --);
                if (n >= 1 && T - dis[city[i]] >= dis[subtree[n]]) {
                    ok[subtree[n]] = true;
                    n --;
                }
            }
        }
    }

    //如果所有原来ok=false的根节点儿子现在ok都变成true了，就说明T是个可行解
    for (; n >= 1 && ok[subtree[n]]; n --);
    return n == 0;
}

int main() {
    //读取树的形状，计算度数以便于判断叶子节点
    scanf("%d", &N);
    for (int i = 1, j = 1; i < N; i ++) {
        int x, y, z;
        scanf("%d%d%d", &x, &y, &z);
        ey[j] = y;
        ez[j] = z;
        enext[j] = elast[x];
        elast[x] = j ++;
        ey[j] = x;
        ez[j] = z;
        enext[j] = elast[y];
        elast[y] = j ++;
        deg[x] ++;
        deg[y] ++;
    }

    //DFS预处理倍增数组等基本信息
    depth[1] = 1;
    dfs_init(1);
    
    //读取军队信息，并按照节点与根的距离dis[city[i]]由大到小排序
    scanf("%d", &M);
    for (int i = 1; i <= M; i ++) {
        scanf("%d", &city[i]);
    }
    sort(city + 1, city + 1 + M, cmp_by_dis);

    //判断无解的情况
    if (M < deg[1]) {
        printf("-1\n");
        return 0;
    }

    //二分答案，上限r = 最大的dis[city[i]] + 根节点关联的最大的边权
    long long l = 0, r = 0;
    for (int j = elast[1]; j; j = enext[j]) {
        r = r < ez[j] ? ez[j] : r;
    }
    r += dis[city[1]];
    while (l < r) {
        long long mid = l + r >> 1;
        if (check(mid)) {
            r = mid;
        } else {
            l = mid + 1;
        }
    }
    printf("%lld\n", l);
    return 0;
}