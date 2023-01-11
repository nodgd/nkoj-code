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

const int MAX_N = 101000 + 5;
const int MAX_M = 202000 + 5;

int T, N, M, P;
int OE, oe[MAX_M][2];
int E, elast[MAX_N], ey[MAX_M << 1], enext[MAX_M << 1];
void add_edge(int x, int y) {
    ey[E] = y, enext[E] = elast[x], elast[x] = E ++;
    ey[E] = x, enext[E] = elast[y], elast[y] = E ++;
}

int fath[MAX_N], slp[MAX_N];
int get_fath(int x) {
    return fath[x] == x ? x : fath[x] = get_fath(fath[x]);
}
void merge_vertex(int x, int y) {
    x = get_fath(x), y = get_fath(y);
    if (x != y) fath[x] = y, slp[y] ^= slp[x];
}

int dfn[MAX_N], dfn_, low[MAX_N], s[MAX_N], s_top;
int K, gr[MAX_N], sg[MAX_N];
vector<int> go[MAX_N];
void dfs_tarjan(int u, int jfa) {
    dfn[u] = low[u] = ++ dfn_;
    s[++ s_top] = u;
    for (int j = elast[u], v; j; j = enext[j]) {
        if (!dfn[v = ey[j]]) {
            dfs_tarjan(v, j);
            low[u] = min(low[u], low[v]);
        } else if (j ^ jfa ^ 1) {
            low[u] = min(low[u], dfn[v]);
        }
    }
    if (low[u] >= dfn[u]) {
        K ++;
        for (int v = 0; v != u; ) {
            gr[v = s[s_top --]] = K;
        }
    }
}
void dfs_sg(int u, int fa) {
    for (int v: go[u]) {
        if (v != fa) {
            dfs_sg(v, u);
            sg[u] ^= sg[v] + 1;
        }
    }
}

int main() {
    for (T = read_int(); T --; ) {
        N = read_int(), M = read_int(), P = read_int();
        for (int i = 1; i <= N; i ++) {
            fath[i] = i, slp[i] = 0;
        }
        int rt = 0;
        for (int i = 1, x; i <= P; i ++, rt = x) {
            x = read_int();
            if (rt) merge_vertex(rt, x);
        }
        OE = 0;
        for (int i = 1; i <= M; i ++) {
            int x = read_int(), y = read_int(), z = read_int();
            if (z == 1) {
                OE ++, oe[OE][0] = x, oe[OE][1] = y;
            } else {
                merge_vertex(x, y);
                if (z & 1) slp[get_fath(x)] ^= 1;
            }
        }

        E = 2;
        for (int i = 1; i <= N; i ++) {
            elast[i] = 0;
        }
        for (int i = 1; i <= OE; i ++) {
            int x = get_fath(oe[i][0]), y = get_fath(oe[i][1]);
            if (x == y) {
                slp[x] ^= 1;
            } else {
                add_edge(x, y);
            }
        }

        for (int i = 1; i <= N; i ++) {
            dfn[i] = gr[i] = 0;
        }
        dfn_ = K = 0;
        rt = get_fath(rt);
        dfs_tarjan(rt, 0);
        for (int i = 1; i <= K; i ++) {
            sg[i] = 0;
            go[i].clear();
        }
        for (int i = 1; i <= N; i ++) {
            if (get_fath(i) == i) {
                sg[gr[i]] ^= slp[i];
            }
        }
        for (int i = 2; i < E; i += 2) {
            int x = gr[ey[i + 1]], y = gr[ey[i]];
            if (x == y) {
                sg[x] ^= 1;
            } else {
                go[x].push_back(y);
                go[y].push_back(x);
            }
        }

        rt = gr[rt];
        dfs_sg(rt, 0);
        printf("%d\n", sg[rt] > 0);
    }
    return 0;
}