#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
void judge_exit(double sco, const char* rep) {
    printf("%.1lf\n", sco);
    exit(0);
}

const int MAX_N = 100000 + 5;

int N;
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
int fath[MAX_N], siz[MAX_N], dep[MAX_N], anc[MAX_N], son[MAX_N], flag[MAX_N];
long long ans1, ans2, res1, res2;

void dfs1(int u, int fa) {
    fath[u] = fa, siz[u] = 1, dep[u] = dep[fa] + 1;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dfs1(v, u);
            siz[u] += siz[v];
            son[u] = siz[son[u]] < siz[v] ? v : son[u];
        }
    }
    if (!flag[u]) flag[u] = flag[fa] = 1, ans1 += 2;
    ans2 += (siz[u] << 1 <= N ? siz[u] : N - siz[u]) * 2;
}
void dfs2(int u, int anc_) {
    anc[u] = anc_;
    if (son[u]) dfs2(son[u], anc_);
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fath[u] && v != son[u]) {
            dfs2(v, v);
        }
    }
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

int main() {
    fin = fopen("input.txt", "r");
    fscanf(fin, "%d", &N);
    for (int i = 1, j = 2; i < N; i ++) {
        int x, y;
        fscanf(fin, "%d%d", &x, &y);
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    fclose(fin);
    dfs1(1, 0);
    dfs2(1, 1);

    fout = fopen("output.txt", "r");
    if (fscanf(fout, "%lld%lld", &res1, &res2) != 2) {
        judge_exit(0, "invalid output");
    }
    if (res1 != ans1) res1 = 0;
    if (res2 != ans2) res2 = 0;
    for (int i = 1, x; i <= N; i ++) {
        if (fscanf(fout, "%d", &x) != 1 || x < 1 || x > N || x == i) {
            judge_exit(0, "invalid output");
        }
        ans1 -= dep[i] + dep[x] - dep[get_lca(i, x)] * 2;
    }
    if (ans1) res1 = 0;
    for (int i = 1, x; i <= N; i ++) {
        if (fscanf(fout, "%d", &x) != 1 || x < 1 || x > N || x == i) {
            judge_exit(0, "invalid output");
        }
        ans2 -= dep[i] + dep[x] - dep[get_lca(i, x)] * 2;
    }
    if (ans2) res2 = 0;
    int sco = (res1 != 0) + (res2 != 0);
    judge_exit(sco * 0.5, "...");
    return 0;
}