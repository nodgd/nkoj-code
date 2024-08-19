#include <bits/stdc++.h>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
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

const int MAX_N = 100000 + 5;
const int MAX_M = 600000 + 5;

int N, M, T, R1, R2;
int E, elast[MAX_N], ela[MAX_N], ey[MAX_M], enext[MAX_M], ed[MAX_M];
int dfn[MAX_N], low[MAX_N], dfn_, nvc, vc[MAX_N], pson[MAX_N], pfa[MAX_N];
int B, bdf[MAX_M], bid[MAX_M], bps[MAX_M], bi[MAX_M], bc[MAX_N];

void add_edge(int x, int y) {
    ey[E] = y, enext[E] = elast[x], elast[x] = E ++;
    ey[E] = x, enext[E] = elast[y], elast[y] = E ++;
}
void dfs_tarjan_1(int u, int jfa) {
    dfn[u] = low[u] = ++ dfn_;
    int t = 0;
    for (int j = elast[u], v; j; j = enext[j]) {
        if (!dfn[v = ey[j]]) {
            dfs_tarjan_1(v, j);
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
void add_backedge(int v, int id) {
    B ++, bdf[B] = dfn[v], bid[B] = id, bps[B] = pson[v];
}
void dfs_tarjan_2(int u, int jfa) {
    dfn[u] = low[u] = ++ dfn_;
    for (int j = elast[u], v; j; j = enext[j]) {
        if (!dfn[v = ey[j]]) {
            pfa[v] = pson[u] = j;
            dfs_tarjan_2(v, j);
            low[u] = min(low[u], low[v]);
        } else if ((j ^ jfa ^ 1) && dfn[v] < dfn[u]) {
            low[u] = min(low[u], dfn[v]);
            add_backedge(v, j);
        }
    }
}

int main() {
    N = read_int(), M = read_int();
    E = 2;
    for (int i = 1; i <= M; i ++) {
        int x = read_int(), y = read_int();
        add_edge(x, y);
    }
    dfs_tarjan_1(1, 0);
    for (int i = 1; i <= N; i ++) {
        ela[i] = elast[i];
        dfn[i] = 0;
    }

    T = read_int();
    for (int tid = 1; tid <= T; tid ++) {
        R1 = read_int(), R2 = N + 1;
        if (nvc > 1 || nvc == 1 && R1 != vc[1]) {
            printf("No\n");
            continue;
        }
        for (int j = elast[R1]; j; j = enext[j]) {
            add_edge(R2, ey[j]);
        }
        ey[E] = R1, enext[E] = elast[R2], elast[R2] = E ++;
        ey[E] = R2, E ++;
        dfn_ = B = pfa[R1] = 0;
        dfs_tarjan_2(R1, 0);

        for (int i = 1; i <= B; i ++) bc[bdf[i]] ++;
        for (int i = 1; i <= N + 1; i ++) bc[i] += bc[i - 1];
        for (int i = B; i >= 1; i --) bi[bc[bdf[i]] --] = i;
        for (int i = 0; i <= N + 1; i ++) bc[i] = 0;
        for (int jj = 1; jj <= B; jj ++) {
            int j = bi[jj], d = jj > 1 ? ed[bps[j]] ^ 1 : 2;
            if (jj > 1) {
                ed[bid[j]] = d, ed[bid[j] ^ 1] = d ^ 1;
            }
            for (int v = ey[bid[j] ^ 1]; v != R1 && !ed[pfa[v]]; v = ey[pfa[v] ^ 1]) {
                ed[pfa[v]] = d, ed[pfa[v] ^ 1] = d ^ 1;
            }
        }

        printf("Yes\n");
        for (int j = 2; j + 2 < E; j += 2) {
            int x = ey[j ^ 1], y = ey[j];
            if (ed[j] == 3) swap(x, y);
            if (y != R2 && dfn[y] != -2) {
                printf("%d %d\n", x, y);
                dfn[y] = -2;
            }
        }
        for (int j = 2; j + 2 < E; j += 2) {
            int x = ey[j ^ 1], y = ey[j];
            if (ed[j] == 3) swap(x, y);
            if (x != R1 && dfn[x] != -3) {
                printf("%d %d\n", x, y == R2 ? R1 : y);
                dfn[x] = -3;
            }
        }

        for (int i = 1; i <= N + 1; i ++) elast[i] = ela[i], dfn[i] = 0;
        for (int i = 2; i < E; i ++) ed[i] = 0;
        E = M * 2 + 2;
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}