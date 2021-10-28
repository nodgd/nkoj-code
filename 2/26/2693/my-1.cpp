#include <bits/stdc++.h>

using namespace std;

typedef double f64;
const int MAX_N = 20000 + 5;

int N, L;
int elast[MAX_N], ey[MAX_N << 1], ez[MAX_N << 1], enext[MAX_N << 1];
int fath[MAX_N], dis[MAX_N], soc[MAX_N], dfn[MAX_N][2], dfn_, id[MAX_N];
f64 fu[MAX_N], sfu[MAX_N], fd[MAX_N], sfd[MAX_N], gl[MAX_N], gr[MAX_N], ans;

void dfs(int u, int fa) {
    fath[u] = fa;
    dfn[u][0] = ++ dfn_;
    id[dfn_] = u;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            soc[u] ++;
            dis[v] = dis[u] + ez[j];
            dfs(v, u);
        }
    }
    dfn[u][1] = dfn_;
}
void dp_d(int u, int fa) {
    fd[u] = u == 1 ? 0 : 1e18;
    for (int v = fath[u]; v; v = fath[v]) {
        f64 t = dis[u] - dis[v] - L;
        fd[u] = min(fd[u], fd[v] + sfd[v] + t * t);
    }
    sfd[u] = sqrt(fd[u]);
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dp_d(v, u);
        }
    }
}
void dp_u(int u, int fa) {
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dp_u(v, u);
        }
    }
    fu[u] = 0;
    if (u == 1) {
        ans = 1e18;
        for (int j = elast[u]; j; j = enext[j]) {
            int s = ey[j];
            f64 f = 1e18;
            for (int j = dfn[s][0]; j <= dfn[s][1]; j ++) {
                int v = id[j];
                f64 t = dis[v] - dis[u] - L;
                f = min(f, fu[v] + sfu[v] + t * t);
            }
            f64 g = min(gl[dfn[s][0] - 1], gr[dfn[s][1] + 1]);
            ans = min(ans, f + g);
        }
    } else if (soc[u]) {
        fu[u] = 1e18;
        for (int j = dfn[u][0] + 1; j <= dfn[u][1]; j ++) {
            int v = id[j];
            f64 t = dis[v] - dis[u] - L;
            fu[u] = min(fu[u], fu[v] + sfu[v] + t * t);
        }
    }
    sfu[u] = sqrt(fu[u]);
}


int main() {
    while (scanf("%d%d", &N, &L) == 2) {
        for (int i = 1, j = 2; i < N; i ++) {
            int x, y, z;
            scanf("%d%d%d", &x, &y, &z);
            ey[j] = y, ez[j] = z, enext[j] = elast[x], elast[x] = j ++;
            ey[j] = x, ez[j] = z, enext[j] = elast[y], elast[y] = j ++;
        }
        dfs(1, 0);
        if (soc[1] <= 1) {
            printf("-1\n");
            continue;
        }
        dp_d(1, 0);
        gl[1] = 1e18;
        for (int i = 2; i <= N; i ++) {
            gl[i] = min(gl[i - 1], soc[id[i]] ? 1e18 : fd[id[i]]);
        }
        gr[N + 1] = 1e18;
        for (int i = N; i >= 2; i --) {
            gr[i] = min(gr[i + 1], soc[id[i]] ? 1e18 : fd[id[i]]);
        }
        dp_u(1, 0);
        printf("%.2lf\n", ans);

        for (int i = 1; i <= N; i ++) {
            elast[i] = 0;
            soc[i] = 0;
            fu[i] = 0;
        }
        dfn_ = 0;
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}