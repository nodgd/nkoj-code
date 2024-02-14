#include <bits/stdc++.h>

using namespace std;

FILE *fin, *fout, *fans, *fsco, *frep;
int full_score;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    fprintf(fsco, "%d\n", sco);
    fprintf(frep, "%s\n", rep);
    exit(0);
}

const int MAX_N = 100000 + 5;
const int MAX_M = 600000 + 5;

int N, M;
int elast[MAX_N];
struct Edge {
    int y, d, next;
} e[MAX_M];
int Ans, dfn[MAX_N], low[MAX_N], dfn_;
int deg_i[MAX_N], deg_o[MAX_N], q[MAX_N];

void dfs_tarjan(int u, int jfa) {
    int flag = u == 1;
    dfn[u] = low[u] = ++ dfn_;
    for (int j = elast[u], v; j; j = e[j].next) {
        if (!dfn[v = e[j].y]) {
            dfs_tarjan(v, j);
            low[u] = min(low[u], low[v]);
            if (low[v] >= dfn[u] && flag -- <= 0) {
                Ans = -1;
            }
        } else if (j ^ jfa ^ 1) {
            low[u] = min(low[u], dfn[v]);
        }
    }
}

int main(int argc, char* argv[]) {
    fin = fopen(argv[1], "r");
    fout = fopen(argv[2], "r");
    fans = fopen(argv[3], "r");
    full_score = atoi(argv[4]);
    fsco = fopen(argv[5], "w");
    frep = fopen(argv[6], "w");

    fscanf(fin, "%d%d", &N, &M);
    e[0].y = N, e[1].y = 1, e[1].next = elast[N], elast[N] = 1;
    for (int i = 1, j = 2; i <= M; i ++) {
        int x, y;
        fscanf(fin, "%d%d", &x, &y);
        e[j].y = y, e[j].next = elast[x], elast[x] = j ++;
        e[j].y = x, e[j].next = elast[y], elast[y] = j ++;
    }
    dfs_tarjan(1, 0);

    if (Ans == -1) {
        if (fscanf(fout, "%d", &Ans) != 1 || Ans != -1) {
            quitf(0, "wrong answer, expect -1");
        }
    } else {
        for (int i = 1, d; i <= M; i ++) {
            if (fscanf(fout, "%d", &d) != 1 || d < 0 || d > 1) {
                quitf(0, "wrong answer, expect 0 or 1");
            }
            e[i << 1].d = d ^ 1;
            e[i << 1 | 1].d = d;
            deg_i[e[i << 1 | d].y] ++;
            deg_o[e[i << 1 | d ^ 1].y] ++;
        }
        if (deg_i[1] != 0 || deg_o[N] != 0) {
            quitf(0, "wrong answer, [1]");
        }

        int qh = 0, qt = 0;
        int cnt_i = 0, cnt_o = 0;
        for (int i = 1; i <= N; i ++) {
            cnt_i += deg_i[i] == 0;
            cnt_o += deg_o[i] == 0;
            if (!deg_i[i]) q[qt ++] = i;
        }
        if (cnt_i != 1 || cnt_o != 1) {
            quitf(0, "wrong answer, [2]");
        }
        while (qh != qt) {
            int u = q[qh ++];
            for (int j = elast[u], v; j; j = e[j].next) {
                if (!e[j].d) continue;
                if (-- deg_i[v = e[j].y] == 0) {
                    q[qt ++] = v;
                }
            }
        }
        if (qh != N) {
            quitf(0, "wrong answer, [3]");
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(full_score, "ok");
    return 0;
}