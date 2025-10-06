#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 100000 + 5;

int N, M;
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
int deg[MAX_N], f[MAX_N], g[MAX_N];

int get_fath(int i) {
    return f[i] == i ? i : f[i] = get_fath(f[i]);
}

int solve() {
    for (int i = 1; i <= N;i ++) f[i] = i;
    for (int i = 1; i <= M; i ++) {
        int x = ey[i << 1 | 1], y = ey[i << 1];
        deg[x] ++, deg[y] ++;
        if (deg[x] >= 4 || deg[y] >= 4) return 1;
        x = get_fath(x), y = get_fath(y);
        if (x == y) return 1;
    }
    for (int i = 1; i <= N; i ++) {
        if (deg[i] < 3) continue;
        int x = get_fath(i);
        if (g[x]) return 1;
        g[x] = i;
    }
    for (int i = 1; i <= N; i ++) {
        if (f[i] != i) continue;
        int dis[3] = {1, 1, 1}, *d = dis, t;
        for (int j = elast[g[i]]; j; j = enext[j], d ++) {
            for (int u = ey[j], v = g[i]; deg[u] == 2; v = u, u = t, *d ++) {
                t = ey[elast[u]] != v ? ey[elast[u]] : ey[enext[elast[u]]];
            }
        }
        sort(dis, dis + 3);
        if (dis[0] >= 2 || dis[0] >= 1 && (dis[1] >= 3 || dis[1] >= 2 && dis[2] >= 5)) return 1;
    }
    return 0;
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d%d", &N, &M);
    for (int i = 1, j = 2; i <= M; i ++) {
        int x, y;
        fscanf(fin, "%d%d", &x, &y);
        ey[j] = y, enext[j] = elast[x], elast[x] = j, j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j, j ++;
    }

    if (fscanf(fout, "%s", buf) != 1 &&
        strcmp(buf, "YES") && strcmp(buf, "NO")) {
        quitf(0, "invalid output, line 1");
    }
    if (strcmp(buf, "YES") == 0) {
        long long sum = 0;
        for (int i = 1; i <= N; i ++) {
            if (fscanf(fout, "%d", &f[i]) != 1 || 
                f[i] < 0 || f[i] > 1e5) {
                quitf(0, "invalid output, line 2");
            }
            sum -= 1ll * f[i] * f[i];
        }
        for (int i = 1; i <= M; i ++) {
            int x = ey[i << 1 | 1], y = ey[i << 1];
            sum += 1ll * f[x] * f[y];
        }
        if (sum < 0) {
            quitf(0, "wrong answer, bad scheme");
        }
    } else {
        if (solve()) {
            quitf(0, "wrong answer, expect 'YES'");
        }
    }

    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}