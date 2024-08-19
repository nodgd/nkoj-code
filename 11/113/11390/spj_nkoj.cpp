#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>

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

typedef long long i64;
const int MAX_N = 100000 + 5;
const int MAX_M = 200000 + 5;

int N, M, T, root;
int E, elast[MAX_N], ey[MAX_M << 1], enext[MAX_M << 1];
int dfn[MAX_N], low[MAX_N], dfn_, s[MAX_N];
int nvc, vc[MAX_N];
i64 ehash[MAX_M << 1];

void add_edge(int x, int y) {
    ey[E] = y, enext[E] = elast[x], elast[x] = E ++;
    ey[E] = x, enext[E] = elast[y], elast[y] = E ++;
}
bool find_edge(int x, int y) {
    i64 t = (i64)x << 20 | y;
    int i = lower_bound(ehash + 1, ehash + 1 + M * 2, t) - ehash;
    return ehash[i] == t;
}
void dfs_tarjan(int u, int jfa) {
    dfn[u] = low[u] = ++ dfn_;
    int t = 0;
    for (int j = elast[u], v; j; j = enext[j]) {
        if (!dfn[v = ey[j]]) {
            dfs_tarjan(v, j);
            low[u] = min(low[u], low[v]);
            t += low[v] >= dfn[u];
        } else if (j ^ jfa ^ 1) {
            low[u] = min(low[u], dfn[v]);
        }
    }
    if (t >= (u == 1 ? 2 : 1)) {
        vc[++ nvc] = u;
    }
}

void bit__modify(int u, int t) {
    for (int j = dfn[u]; j <= N; j += j & -j) {
        s[j] += t;
    }
    for (int j = low[u] + 1; j <= N; j += j & -j) {
        s[j] -= t;
    }
}
int bit__query(int u) {
    int t = 0;
    for (int j = dfn[u]; j >= 1; j -= j & -j) {
        t += s[j];
    }
    return t;
}

int fath[MAX_N];

void dfs_init(int u, int fa) {
    fath[u] = fa;
    dfn[u] = ++ dfn_;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dfs_init(v, u);
        }
    }
    low[u] = dfn_;
}
void dfs_check(int u, int fa, int tid) {
    fath[u] = fa;
    if (u != root) {
        if (bit__query(u)) {
            sprintf(buf, "query %d: wrong answer: two path %d-..-%d", tid, root, u);
            quitf(0, buf);
        }
        bit__modify(u, 1);
    }
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dfs_check(v, u, tid);
        }
    }
    if (u != root) {
        bit__modify(u, -1);
    }
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    // 先把图读进来，跑个tarjan看看情况
    N = read_int(), M = read_int();
    E = 2;
    for (int i = 1; i <= M; i ++) {
        int x = read_int(), y = read_int();
        ehash[i * 2 - 1] = (i64)x << 32 | y;
        ehash[i * 2 - 0] = (i64)y << 32 | x;
        add_edge(x, y);
    }
    sort(ehash + 1, ehash + 1 + M * 2);
    dfs_tarjan(1, 0);
    for (int i = 1; i <= N; i ++) {
        elast[i] = dfn[i] = low[i] = 0;
    }

    T = read_int();
    for (int tid = 1; tid <= T; tid ++) {
        root = read_int();
        // 先判Yes和No
        int Ans = !nvc || nvc == 1 && vc[1] == root;
        if (!Ans) {
            if (fscanf(fout, "%s", buf) != 1 || strcmp(buf, "No")) {
                sprintf(buf, "query %d: expect 'No'", tid);
                quitf(0, buf);
            }
        } else {
            if (fscanf(fout, "%s", buf) != 1 || strcmp(buf, "Yes")) {
                sprintf(buf, "query %d: expect 'Yes'", tid);
                quitf(0, buf);
            }

            // 读第1棵树，搞个dfs序
            E = 2, dfn_ = 0;
            for (int i = 1, x, y; i < N; i ++) {
                if (fscanf(fout, "%d%d", &x, &y) != 2 || !find_edge(x, y)) {
                    sprintf(buf, "query %d: tree %d: read edge failed");
                }
                add_edge(x, y);
            }
            dfs_init(root, 0);
            for (int i = 1; i <= N; i++) {
                elast[i] = 0;
            }

            // 读第2棵树，dfs的时候验证
            E = 2;
            for (int i = 1, x, y; i < N; i ++) {
                if (fscanf(fout, "%d%d", &x, &y) != 2 || !find_edge(x, y)) {
                    sprintf(buf, "query %d: tree %d: read edge failed");
                }
                add_edge(x, y);
            }
            dfs_check(root, 0, tid);

            // 清空
            for (int i = 1; i <= N; i ++) {
                elast[i] = dfn[i] = 0;
            }
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}