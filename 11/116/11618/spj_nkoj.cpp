#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 100 + 5;
const int MAX_M = 300 + 5;

int T, N, M;
struct Edge {
    int x, y, c;
} edge[MAX_M];
int elast[MAX_N], ey[MAX_M << 1], enext[MAX_M << 1];

namespace Solver {
    int fath[MAX_N], dis[MAX_N];
    int dfn[MAX_N], low[MAX_N], dfn_, s[MAX_N], s_top;
    int K, gr[MAX_N], deg[MAX_N];
    int nb, be[MAX_M], bg[MAX_N];

    int get_fath(int i) {
        if (fath[i] != i) {
            int f = fath[i];
            fath[i] = get_fath(f);
            dis[i] ^= dis[f];
        }
        return fath[i];
    }
    int check_bipartite(int i_skip = -1) {
        // 检查连通性、是否是二分图
        int res = 0;
        for (int i = 1; i <= N; i ++) {
            fath[i] = i, dis[i] = 0;
        }
        for (int i = 1; i <= M; i ++) {
            if (i == i_skip) continue;
            int x = edge[i].x, y = edge[i].y;
            int fx = get_fath(x), fy = get_fath(y);
            if (fx != fy) {
                fath[fx] = fy;
                dis[fx] = dis[x] ^ dis[y] ^ 1;
            } else if (dis[x] == dis[y]) {
                res |= 1;
            }
        }
        for (int i = 1; i <= N; i ++) {
            if (get_fath(i) != get_fath(1)) {
                res |= 2;
            }
        }
        return res;
    }
    void dfs_tarjan(int u, int fa) {
        dfn[u] = low[u] = ++ dfn_;
        s[++ s_top] = u;
        for (int j = elast[u], v; j; j = enext[j]) {
            if (!dfn[v = ey[j]]) {
                dfs_tarjan(v, u);
                low[u] = min(low[u], low[v]);
            } else if (v != fa) {
                low[u] = min(low[u], dfn[v]);
            }
        }
        if (dfn[u] == low[u]) {
            K ++;
            // printf("    K=%d:", K);
            for (int v = 0; v != u; ) {
                v = s[s_top --];
                // printf("%d,", v);
                gr[v] = K;
            }
            // printf("\n");
        }
    }
    int check_case_1(int bg_ = -1) {
        // 二分图，检查边双树是否是链
        for (int i = 1; i <= N; i ++) {
            elast[i] = dfn[i] = deg[i] = 0;
        }
        K = dfn_ = 0;
        for (int i = 1, j = 2; i <= M; i ++) {
            int x = edge[i].x, y = edge[i].y;
            if (bg[x] == bg_ || bg[y] == bg_) continue;
            ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
            ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
        }
        for (int i = 1; i <= N; i ++) {
            if (bg[i] == bg_) continue;
            dfs_tarjan(i, 0);
            break;
        }
        for (int i = 1; i <= M; i ++) {
            int x = edge[i].x, y = edge[i].y;
            if (bg[x] == bg_ || bg[y] == bg_) continue;
            int u = gr[x], v = gr[y];
            if (u == v) continue;
            deg[u] ++, deg[v] ++;
            // printf("  x=%d,y=%d,u=%d,v=%d,deg=%d,%d\n", x, y, u, v, deg[u], deg[v]);
            if (deg[u] >= 3 || deg[v] >= 3) {
                return 0;
            }
        }
        return 1;
    }
    int check_case_2() {
        // 二分图+一条边，已找出所有坏边
        // 去掉所有坏边之后，划分连通块
        for (int i = 1; i <= N; i ++) {
            fath[i] = i;
        }
        for (int i = 1; i <= M; i ++) {
            if (edge[i].c == -1) continue;
            int x = edge[i].x, y = edge[i].y;
            fath[get_fath(x)] = get_fath(y);
        }
        for (int i = 1; i <= N; i ++) {
            bg[i] = get_fath(i);
        }
        // 枚举连通块删除，按case1检查
        for (int k = 1; k <= N; k ++) {
            if (bg[k] != k) continue;
            int res = check_case_1(k);
            // printf("  k=%d,res=%d\n", k, res);
            if (res) return res;
        }
        return 0;
    }
    int run() {
        int res = check_bipartite();
        if (res & 2) {
            // 不连通，直接寄
            // printf("check: case0\n");
            return 0;
        } else if (~res & 1) {
            // 是连通的二分图，检查边双树
            res = check_case_1();
            // printf("check: case1, res=%d\n", res);
            return res;
        }
        // 连通但不是二分图
        // 先求出所有边，删它之后剩余是二分图
        nb = 0;
        for (int i = 1; i <= M; i ++) {
            res = check_bipartite(i);
            if (~res & 1) {
                be[++ nb] = i;
                edge[i].c = -1;
            }
        }
        if (nb) {
            // 二分图+一条边
            res = check_case_2();
            // printf("check: case2, nb=%d,res=%d\n", nb, res);
            return res;
        }
        // printf("check: case3\n");
        return 1;
    }
}
namespace Checker {
    int vis[MAX_N];
    void dfs(int u, int fc) {
        vis[u] |= 1 << fc;
        for (int j = elast[u]; j; j = enext[j]) {
            int v = ey[j], c = edge[j >> 1].c;
            if (c != fc && (~vis[v] >> c & 1)) {
                dfs(v, c);
            }
        }
    }
    void run(int tid) {
        // 再次建图
        for (int i = 1; i <= N; i ++) {
            elast[i] = 0;
        }
        for (int i = 1, j = 2; i <= M; i ++) {
            int x = edge[i].x, y = edge[i].y;
            ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
            ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
        }
        // 枚举起点，检查所有点
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= N; j ++) {
                vis[j] = 0;
            }
            dfs(i, 0);
            dfs(i, 1);
            for (int j = 1; j <= N; j ++) {
                if (!vis[j]) {
                    sprintf(buf, "case %d: s=%d t=%d, no alternating path", tid, i, j);
                    quitf(0, buf);
                }
            }
        }
    }
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d", &T);
    for (int tid = 1; tid <= T; tid ++) {
        fscanf(fin, "%d%d", &N, &M);
        for (int i = 1; i <= M; i ++) {
            fscanf(fin, "%d%d", &edge[i].x, &edge[i].y);
            // if (tid == 124) printf("%d %d\n", edge[i].x, edge[i].y);
        }
        int ans = Solver::run();
        if (!ans) {
            if (fscanf(fout, "%s", buf) != 1 || strcmp(buf, "IMPOSSIBLE")) {
                sprintf(buf, "case %d: wrong answer, expect IMPOSSIBLE", tid);
                quitf(0, buf);
            }
        } else {
            if (fscanf(fout, "%s", buf) != 1 || strlen(buf) != M) {
                sprintf(buf, "case %d: invalid output, expect string length=M", tid);
                quitf(0, buf);
            }
            for (int i = 1; i <= M; i ++) {
                if (buf[i - 1] == 'R') {
                    edge[i].c = 0;
                } else if (buf[i - 1] == 'B') {
                    edge[i].c = 1;
                } else {
                    sprintf(buf, "case %d: invalid output, expect 'R' or 'B'", tid);
                    quitf(0, buf);
                }
            }
            Checker::run(tid);
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
}