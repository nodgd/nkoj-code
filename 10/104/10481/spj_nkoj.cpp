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

const int MAX_N = 1000000 + 5;
const int MAX_M = 2000000 + 5;

int T, N, M, Mans;
int E, elast[MAX_N], ey[MAX_M], enext[MAX_M];
int dfn[MAX_N], low[MAX_N], dfn_;
int s[MAX_N], ins[MAX_N], s_top;
int K, gr[MAX_N];

void dfs_tarjan(int u, int fa) {
    dfn[u] = low[u] = ++ dfn_;
    s[++ s_top] = u, ins[u] = 1;
    for (int j = elast[u], v; j; j = enext[j]) {
        if (!dfn[v = ey[j]]) {
            dfs_tarjan(v, u);
            low[u] = low[u] > low[v] ? low[v] : low[u];
        } else if (ins[v]) {
            low[u] = low[u] > dfn[v] ? dfn[v] : low[u];
        }
    }
    if (low[u] >= dfn[u]) {
        K ++;
        for (int v = 0; v != u; ) {
            v = s[s_top --];
            ins[v] = 0;
            gr[v] = K;
        }
    }
}

int solve() {
    K = dfn_ = s_top = 0;
    for (int i = 1; i <= N; i ++) {
        dfn[i] = 0;
    }
    for (int i = 1; i <= N; i ++) {
        if (!dfn[i]) {
            dfs_tarjan(i, 0);
        }
    }
    if (K == 1) return 0;
    for (int i = 1; i <= K; i ++) {
        dfn[i] = 0, low[i] = 0;
    }
    for (int u = 1; u <= N; u ++) {
        for (int j = elast[u], v; j; j = enext[j]) {
            if (gr[u] != gr[v = ey[j]]) {
                dfn[gr[u]] ++, low[gr[v]] ++;
            }
        }
    }
    int a = 0, b = 0;
    for (int i = 1; i <= K; i ++) {
        a += dfn[i] == 0;
        b += low[i] == 0;
    }
    return a < b ? b : a;
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    T = read_int();
    for (int tid = 1; tid <= T; tid ++) {
        N = read_int(), M = read_int(), E = 0;
        for (int i = 1; i <= M; i ++) {
            int x = read_int(), y = read_int();
            ey[i] = y, enext[i] = elast[x], elast[x] = i;
        }
        int ans = solve();

        if (fscanf(fout, "%d", &Mans) != 1 || Mans != ans) {
            quitf(0, "wrong answer: ans");
        }
        for (int i = 1, x, y; i <= Mans; i ++) {
            if (fscanf(fout, "%d%d", &x, &y) != 2 || 
                x < 1 || x > N || y < 1 || y > N) {
                quitf(0, "wrong answer: x,y");
            }
            ey[M + i] = y, enext[M + i] = elast[x], elast[x] = M + i;
        }
        ans = solve();
        if (ans > 0) {
            quitf(0, "wrong answer: scheme");
        }
        for (int i = 1; i <= N; i ++) {
            elast[i] = 0;
        }
    }

    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}