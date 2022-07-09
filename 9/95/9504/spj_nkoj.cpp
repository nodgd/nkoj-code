#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void judge_exit(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 400000 + 5;

int N, M;
int a[MAX_N], b[MAX_N];
int E, elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
char vis[MAX_N], ans[MAX_N];
int dfn[MAX_N], low[MAX_N], dfn_, B;

void add_edge(int x, int y) {
    ey[E] = y, enext[E] = elast[x], elast[x] = E ++;
    ey[E] = x, enext[E] = elast[y], elast[y] = E ++;
}
void dfs_solve(int u) {
    vis[u] = 1;
    for (int j = elast[u]; j; j = enext[j]) {
        if (!ans[j >> 1]) {
            ans[j >> 1] = '0' + (j & 1);
            if (!vis[ey[j]]) dfs_solve(ey[j]);
        }
    }
}
void dfs_tarjan(int u, int jf) {
    dfn[u] = low[u] = ++ dfn_;
    for (int j = elast[u], v; j; j = enext[j]) {
        if (!dfn[v = ey[j]]) {
            dfs_tarjan(v, j);
            low[u] = low[u] > low[v] ? low[v] : low[u];
        } else if (j ^ jf ^ 1) {
            low[u] = low[u] > dfn[v] ? dfn[v] : low[u];
        }
    }
    B += jf && low[u] >= dfn[u];
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        judge_exit(0, "file error");
    }

    fscanf(fin, "%d%d", &N, &M);
    for (int i = 1; i <= M; i ++) {
        fscanf(fin, "%d", &a[i]);
    }
    for (int i = 1; i <= M; i ++) {
        fscanf(fin, "%d", &b[i]);
    }
    E = 2;
    for (int i = 1; i <= M; i ++) {
        add_edge(a[i], b[i]);
    }
    for (int i = 1; i <= N; i ++) {
        if (!vis[i]) dfs_solve(i);
    }
    for (int i = 1; i <= N; i ++) {
        elast[i] = 0;
    }
    E = 2;


    for (int i = 1; i <= N; i ++) {
        add_edge(i, i + N);
    }
    for (int i = 1; i <= M; i ++) {
        if (ans[i] == '0') {
            add_edge(a[i], b[i] + N);
        } else {
            add_edge(b[i], a[i] + N);
        }
    }
    for (int i = 1; i <= N + N; i ++) {
        if (!dfn[i]) dfs_tarjan(i, 0);
    }
    int Bans = B;
    for (int i = 1; i <= N + N; i ++) {
        elast[i] = dfn[i] = low[i] = 0;
    }
    dfn_ = B = 0, E = 2;

    if (fscanf(fout, "%[01]", ans + 1) != 1) {
        judge_exit(0, "read answer error");
    } else if (strlen(ans + 1) != M) {
        judge_exit(0, "invalid output");
    }
    for (int i = 1; i <= N; i ++) {
        add_edge(i, i + N);
    }
    for (int i = 1; i <= M; i ++) {
        if (ans[i] == '0') {
            add_edge(a[i], b[i] + N);
        } else {
            add_edge(b[i], a[i] + N);
        }
    }
    for (int i = 1; i <= N + N; i ++) {
        if (!dfn[i]) {
            dfs_tarjan(i, 0);
        }
    }
    if (B != Bans) {
        judge_exit(0, "wrong answer");
    } if (fscanf(fout, "%s", buf) != -1) {
        judge_exit(0, "extra output");
    }
    judge_exit(1, "ok");
    return 0;
}