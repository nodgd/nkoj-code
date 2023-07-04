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

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, fin), rp = rb, *rp ++) : *rp ++;
}
inline int read_int() {
    int x = 0;
    char ch = read_char(), flag = 0;
    while (ch != '-' && (ch < '0' || ch > '9')) {
        ch = read_char();
    }
    if (ch == '-') {
        flag = 1;
        ch = read_char();
    }
    for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
        x = x * 10 + (ch - '0');
    }
    return flag ? -x : x;
}

const int MAX_N = 200000 + 5;
const int MAX_M = 500000 + 5;

int T, N, M;
int E, elast[MAX_N], ey[MAX_M], enext[MAX_M];
int w[MAX_N], deg[MAX_N];
int dfn[MAX_N], low[MAX_N], dfn_;

void add_edge(int x, int y) {
    E ++, ey[E] = y, enext[E] = elast[x], elast[x] = E;
    E ++, ey[E] = x, enext[E] = elast[y], elast[y] = E;
}

void dfs_tarjan(int u, int fa) {
    int flag = u == 1;
    dfn[u] = low[u] = ++ dfn_;
    for (int j = elast[u], v; j; j = enext[j]) {
        if (!dfn[v = ey[j]]) {
            dfs_tarjan(v, u);
            low[u] = low[u] > low[v] ? low[v] : low[u];
            if (low[v] >= dfn[u] && -- flag < 0) {
                quitf(0, "wrong answer: scheme");
            }
        } else {
            low[u] = low[u] > dfn[v] ? dfn[v] : low[u];
        }
    }
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    T = read_int();
    for (int tid = 1; tid <= T; tid ++) {
        N = read_int();
        for (int i = 1; i <= N; i ++) {
            w[i] = read_int();
        }
        for (int i = 1, j = 1; i < N; i ++) {
            int x = read_int(), y = read_int();
            deg[x] ++, deg[y] ++;
            add_edge(x, y);
        }
        int wc = 0, w1 = 2e9, v1 = 0, w2 = 2e9;
        long long ws = 0, s = 0;
        for (int i = 1; i <= N; i ++) {
            if (deg[i] == 1) wc ++, ws += w[i];
            if (w1 > w[i]) w2 = w1, w1 = w[i], v1 = i;
            else if (w2 > w[i]) w2 = w[i];
        }
        if (wc == 3 && deg[v1] == 3) {
            ws += w2;
        } else if (wc & 1) {
            ws += w1;
        }

        if (fscanf(fout, "%d", &M) != 1 || 
            M != wc + 1 >> 1) {
            quitf(0, "wrong answer: M");
        }
        for (int i = 1, x, y; i <= M; i ++) {
            if (fscanf(fout, "%d%d", &x, &y) != 2 ||
                x < 1 || x > N || y < 1 || y > N) {
                quitf(0, "wrong answer: invalid edge");
            }
            add_edge(x, y);
            s += w[x], s += w[y];
        }
        if (s != ws) {
            printf("tid=%d, ws=%lld,wc=%d   M=%d,s=%lld\n", tid, ws, wc, M, s);
            quitf(0, "wrong answer: cost");
        }

        dfs_tarjan(1, 0);
        for (int i = 1; i <= N; i ++) {
            elast[i] = 0, deg[i] = 0, dfn[i] = 0;
        }
        N = M = E = dfn_ = 0;
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}