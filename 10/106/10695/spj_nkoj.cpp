#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 32768 + 5;
const int MAX_M = MAX_N * 18;

int Q, n, N, M;
int elast[MAX_N], ey[MAX_M], enext[MAX_M];
int Ans, id[MAX_N], dis[MAX_N], *vis = dis, cnt[MAX_N], q[MAX_N], qh, qt;

int solve() {
    if (!Ans) return 0;
    for (int i = 0; i < N; i ++) dis[i] = -1;
    for (int i = 0; i <= n; i ++) cnt[i] = 0;
    q[qh = 0] = dis[0] = 0, qt = 1;
    while (qh != qt) {
        int u = q[qh ++];
        cnt[dis[u]] ++;
        for (int j = elast[u], v; j; j = enext[j]) {
            if (dis[v = ey[j]] == -1) {
                dis[v] = dis[u] + 1;
                q[qt ++] = v;
            }
        }
    }
    if (qh != N) return 0;

    for (int i = 0, t = 1; i <= n; i ++, t = t * (n + 1 - i) / i) {
        if (cnt[i] != t) return 0;
        cnt[i] = 0;
    }
    id[0] = 0;
    for (int i = 1, t = 1; i < N; i ++) {
        int u = q[i];
        id[u] = 0;
        if (dis[u] == 1) {
            id[u] = t, t <<= 1;
        } else {
            int k = 0;
            for (int j = elast[u], v; j; j = enext[j]) {
                if (dis[v = ey[j]] == dis[u] - 1) {
                    id[u] |= id[v], k ++;
                }
            }
            if (k != dis[u]) return 0;
            for (int j = elast[u], v; j; j = enext[j]) {
                if (dis[v = ey[j]] == dis[u] - 1) {
                    int t = id[u] ^ id[v];
                    if (t & t - 1) return 0;
                    if (id[u] != id[v] + t) return 0;
                }
            }
        }
    }
    for (int i = 0; i <= N; i ++) vis[i] = 0;
    for (int i = 1; i <= N; i ++) {
        if (vis[id[i]]) return 0;
        vis[id[i]] = 1;
    }
    return 1;
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    for (fscanf(fin, "%d", &Q); Q --; ) {
        fscanf(fin, "%d%d", &N, &M);
        Ans = 1;
        for (n = 1; 1 << n < N; n ++);
        if (1 << n != N) Ans = 0;
        if (N * n / 2 != M) Ans = 0;
        for (int i = 0; i < N; i ++) elast[i] = 0;
        for (int i = 1, j = 2; i <= M; i ++) {
            int x, y;
            fscanf(fin, "%d%d", &x, &y);
            if (!Ans) continue;
            ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
            ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
        }
        Ans = solve();
        
        if (!Ans) {
            if (fscanf(fout, "%d", &Ans) != 1 || Ans != -1) {
                quitf(0, "wrong answer, expect -1");
            }
        } else {
            for (int i = 0; i < N; i ++) vis[i] = 0;
            for (int i = 0; i < N; i ++) {
                if (fscanf(fout, "%d", &id[i]) != 1 || 
                    id[i] < 0 || id[i] >= N || vis[id[i]]) {
                    quitf(0, "wrong answer, expect id in [0,N-1]");
                }
                vis[id[i]] = 1;
            }
            for (int i = 1; i <= M; i ++) {
                int x = ey[i << 1 | 1], y = ey[i << 1];
                int t = id[x] ^ id[y], s = id[x] - id[y];
                if ((t & t - 1) || (s >= 0 ? s : -s) != t) {
                    quitf(0, "wrong answer, id[x]^id[y]!=2^k");
                }
            }
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}