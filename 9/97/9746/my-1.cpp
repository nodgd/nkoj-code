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

char wb[BUFFER_SIZE], *wp = wb;
inline void write_flush() {
    fwrite(wb, 1, wp - wb, stdout);
    wp = wb;
}
inline void write_char(char c) {
    *wp ++ = c;
    if (wp == wb + BUFFER_SIZE) {
        write_flush();
    }
}
inline void write_int(int x) {
    if (x == 0) {
        write_char('0');
    } else if (x < 0) {
        write_char('-');
        x = -x;
    }
    static char b[32], i;
    for (i = 1; x; i ++) {
        b[i] = x % 10 + '0';
        x /= 10;
    }
    for (i --; i; i --) {
        write_char(b[i]);
    }
}
inline void write_string(const char* s) {
    for (; *s; write_char(*s ++));
}

const int MAX_N = 1000000 + 5;
const int P1 = 998244353, B1 = 29;
const int P2 = 1000000007, B2 = 0x19260817;
const int INF32 = 1e9 + 10;

int N, M, LG;
int elast[MAX_N];
struct Edge {
    int y, z, next;
} e[MAX_N];
int dfn[MAX_N], dfn_, low[MAX_N], s[MAX_N], s_top, ins[MAX_N];
int dis[MAX_N], ans[MAX_N], pw[MAX_N], go[MAX_N][22], ha[MAX_N][22];

bool cmp_path(int zu, int u, int zv, int v) {
    if (dis[u] != dis[v]) return dis[u] > dis[v];
    if (zu != zv) return zu < zv;
    for (int j = LG, d = dis[u]; j >= 0; j --) {
        if (1 << j <= d && ha[u][j] == ha[v][j]) {
            u = go[u][j], v = go[v][j], d -= 1 << j;
        }
    }
    return ha[u][0] < ha[v][0];
}
void dfs_tarjan(int u, int fa) {
    dfn[u] = low[u] = ++ dfn_;
    s[++ s_top] = u, ins[u] = 1;
    int self_loop = 0;
    for (int j = elast[u], v; j; j = e[j].next) {
        if (!dfn[v = e[j].y]) {
            dfs_tarjan(v, u);
            low[u] = min(low[u], low[v]);
        } else if (ins[v]) {
            low[u] = min(low[u], dfn[v]);
        }
        self_loop |= v == u;
    }
    if (dfn[u] != low[u]) return;
    int cnt = 0;
    for (int v = 0; v != u; ) {
        v = s[s_top --];
        ins[v] = 0;
        dis[v] = INF32;
        cnt ++;
    }
    if (cnt > 1 || self_loop) {
        dis[u] = INF32;
    } else {
        dis[u] = 0;
        int y = 0, z = INF32;
        for (int j = elast[u], yy; j; j = e[j].next) {
            if (dis[yy = e[j].y] > N) {
                dis[u] = INF32;
                break;
            } else if (cmp_path(e[j].z, e[j].y, z, y)) {
                y = e[j].y, z = e[j].z;
            }
        }
        if (dis[u] <= N) {
            if (!y) {
                dis[u] = 0, ans[u] = 0;
            } else {
                dis[u] = dis[y] + 1;
                ans[u] = (z + 1ll * B1 * ans[y]) % P1;
                go[u][0] = y, ha[u][0] = z;
            }
            for (int j = 1; 1 << j <= dis[u]; j ++) {
                int v = go[u][j - 1];
                go[u][j] = go[v][j - 1];
                ha[u][j] = (ha[u][j - 1] + 1ll * pw[1 << j - 1] * ha[v][j - 1]) % P2;
            }
        }
    }
}
int main() {
    N = read_int(), M = read_int();
    for (LG = 1; 1 << LG + 1 <= N; LG ++);
    for (int i = 1, x; i <= M; i ++) {
        x = read_int();
        e[i].y = read_int();
        e[i].z = read_int();
        e[i].next = elast[x];
        elast[x] = i;
    }
    pw[0] = 1;
    for (int i = 1; i <= N; i ++) {
        pw[i] = 1ll * pw[i - 1] * B2 % P2;
    }
    for (int i = 1; i <= N; i ++) {
        if (!dfn[i]) {
            dfs_tarjan(i, 0);
        }
    }
    for (int i = 1; i <= N; i ++) {
        if (dis[i] > N) {
            write_string("Infinity\n");
        } else {
            ans[i] = 1ll * ans[i] * B1 % P1;
            write_int(ans[i]), write_char('\n');
        }
    }
    write_flush();
    return 0;
}