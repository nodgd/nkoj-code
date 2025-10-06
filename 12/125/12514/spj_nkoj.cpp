const int Ans = 0x0;

#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 100000 + 5;
const int MAX_M = 400000 + 5;

int N, M;
int elast[MAX_N], ey[MAX_M], enext[MAX_M];
int G, g[MAX_N], L, R, vis_, vis[MAX_N];

void dfs(int u) {
    vis[u] = ++ vis_;
    for (int j = elast[u], v; j; j = enext[j]) {
        if (!vis[v = ey[j]] && L <= v && v <= R) {
            dfs(v);
        }
    }
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d%d", &N, &M);
    if (fscanf(fout, "%d", &G) != 1 || G != Ans) {
        quitf(0, "wrong answer, line 1");
    }
    for (int i = 1; i <= G; i ++) {
        if (fscanf(fout, "%d", &g[i]) != 1 || 
            g[i] < 1 || g[i] + g[i - 1] > N ||
            i == G && g[i] + g[i - 1] != N) {
            quitf(0, "invalid output, line 2");
        }
        g[i] += g[i - 1];
    }
    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }
    
    for (int i = 1, j = 1; i <= M; i ++) {
        int x, y;
        fscanf(fin, "%d%d", &x, &y), x ++, y ++;
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    for (int i = 1; i <= G; i ++) {
        L = g[i - 1] + 1, R = g[i];
        dfs(g[i]);
        if (vis_ != g[i]) {
            quitf(0, "wrong answer, not connected");
        }
    }
    quitf(1, "ok");
    return 0;
}