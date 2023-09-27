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

const int MAX_N = 200000 + 5;

int N, M;
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
char ez[MAX_N], s[MAX_N];
int q[MAX_N], qh, qt, vis[MAX_N], fath[MAX_N];

int get_fath(int i) {
    return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
}

int solve() {
    for (int i = 1; i <= N; i ++) fath[i] = i;
    qh = qt = 0;
    for (int i = 1; i <= M; i ++) {
        int x = ey[i << 1 | 1], y = ey[i << 1];
        if (ez[i] == s[x] && ez[i] == s[y]) {
            fath[get_fath(y)] = get_fath(x);
            if (!vis[x]) vis[x] = 1, q[qt ++] = x;
            if (!vis[y]) vis[y] = 1, q[qt ++] = y;
        }
    }
    while (qh != qt) {
        int x = q[qh ++];
        for (int j = elast[x], y; j; j = enext[j]) {
            if (ez[j >> 1] != s[x] && ez[j >> 1] == s[y = ey[j]]) {
                fath[get_fath(y)] = get_fath(x);
                if (!vis[y]) vis[y] = 1, q[qt ++] = y;
            }
        }
    }
    return qh == N;
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d %d", &N, &M);
    for (int i = 1, j = 2; i <= M; i ++) {
        int x, y;
        fscanf(fin, "%d%d%s", &x, &y, buf);
        ez[j >> 1] = buf[0];
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    fscanf(fin, "%s", s + 1);
    
    int Ans = solve();
    if (fscanf(fout, "%s", buf) != 1 || 
        strcmp(buf, Ans ? "Yes" : "No")) {
        quitf(0, "wrong answer, line 1");
    }
    if (Ans) {
        for (int i = 1; i <= N; i ++) fath[i] = i;
        for (int i = 1, j; i < N; i ++) {
            if (fscanf(fout, "%d", &j) != 1 || 
                j < 1 || j > M || vis[j] == 2) {
                quitf(0, "invalid output, line 2");
            }
            vis[j] = 2;
            int x = ey[j << 1 | 1], y = ey[j << 1];
            int fx = get_fath(x), fy = get_fath(y);
            if (fx == fy) {
                quitf(0, "wrong answer, not tree");
            }
            fath[fy] = fx;
            if (s[x] == ez[j]) s[x] = 0;
            if (s[y] == ez[j]) s[y] = 0;
        }
        for (int i = 1; i <= N; i ++) {
            if (s[i]) {
                quitf(0, "wrong answer, vertex %d not satisfy");
            }
        }
    }
    
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}