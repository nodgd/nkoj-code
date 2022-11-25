#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void judge_exit(int sco, const char* rep) {
    printf("%d\n", sco);
    exit(0);
}

const int MAX_N = 1000000 + 5;

int N, C, K;
int E, elast[MAX_N], ey[MAX_N << 2], enext[MAX_N << 2];
int deg[MAX_N];
int dfn[MAX_N], low[MAX_N], dfn_;

int min(int a, int b) {
    return a < b ? a : b;
}
void add_edge(int x, int y) {
    ey[E] = y, enext[E] = elast[x], elast[x] = E, E ++;
    ey[E] = x, enext[E] = elast[y], elast[y] = E, E ++;
}
void dfs_tarjan(int u, int jfa) {
    dfn[u] = low[u] = ++ dfn_;
    for (int j = elast[u], v; j; j = enext[j]) {
        if (!dfn[v = ey[j]]) {
            dfs_tarjan(v, j);
            low[u] = min(low[u], low[v]);
        } else if (j ^ jfa ^ 1) {
            low[u] = min(low[u], dfn[v]);
        }
    }
    if (u > 1 && dfn[u] == low[u]) {
        judge_exit(0, "wrong answer");
    }
}
int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) judge_exit(0, "file error");

    fscanf(fin, "%d", &N);
    E = 2;
    for (int i = 1; i < N; i ++) {
        int x, y;
        fscanf(fin, "%d%d", &x, &y);
        add_edge(x, y);
        deg[x] ++, deg[y] ++;
    }
    for (int i = 1; i <= N; i ++) {
        C += deg[i] == 1;
    }
    C = C + 1 >> 1;
    
    if (fscanf(fout, "%d", &K) != 1 || K != C) {
        judge_exit(0, "K wrong answer");
    }
    for (int i = 1; i <= K; i ++) {
        int x, y;
        if (fscanf(fout, "%d%d", &x, &y) != 2) {
            judge_exit(0, "read edge failed");
        }
        if (x < 1 || x > N || y < 1 || y > N) {
            judge_exit(0, "invalid edge");
        }
        add_edge(x, y);
    }
    if (fscanf(fout, "%s", buf) != -1) {
        judge_exit(0, "extra output");
    }
    dfs_tarjan(1, 0);
    judge_exit(1, "ok");
    return 0;
}