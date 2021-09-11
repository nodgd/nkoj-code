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

const int MAX_N = 500000 + 5;

int N, Q;
int go[MAX_N];
int elast[MAX_N], ey[MAX_N], enext[MAX_N];
vector<int> ee;
int fath[MAX_N], dep[MAX_N], siz[MAX_N], son[MAX_N], anc[MAX_N];
int vis[MAX_N], top[MAX_N], csz[MAX_N], cid[MAX_N], cid_;

int get_fath(int u) {
    return fath[u] ? fath[u] = get_fath(fath[u]) : u;
}
void dfs_tcp_1(int u, int fa) {
    fath[u] = fa, siz[u] = 1, cid[u] = cid_;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa && !vis[v]) {
            vis[v] = -1, dep[v] = dep[u] + 1;
            dfs_tcp_1(v, u);
            siz[u] += siz[v];
            son[u] = siz[son[u]] < siz[v] ? v : son[u];
        }
    }
}
void dfs_tcp_2(int u, int anc_, int top_) {
    anc[u] = anc_, top[u] = top_;
    if (son[u]) dfs_tcp_2(son[u], anc_, top_);
    for (int j = elast[u], v; j; j = enext[j]) {
        if (fath[v = ey[j]] == u && v != son[u]) {
            dfs_tcp_2(v, v, top_);
        }
    }
}
int get_lca(int u, int v) {
    while (anc[u] != anc[v]) {
        if (dep[anc[u]] > dep[anc[v]]) {
            u = fath[anc[u]];
        } else {
            v = fath[anc[v]];
        }
    }
    return dep[u] < dep[v] ? u : v;
}

int main() {
    N = read_int(), Q = read_int();
    for (int i = 1; i <= N; i ++) {
        go[i] = read_int();
        if (get_fath(i) != get_fath(go[i])) {
            fath[get_fath(i)] = get_fath(go[i]);
            ey[i] = i, enext[i] = elast[go[i]], elast[go[i]] = i;
        } else {
            ee.push_back(i);
        }
    }
    for (int &i = cid_ = 0; i < (int) ee.size(); i ++) {
        int n = 0, u = ee[i], v = ee[i];
        do v = go[v], vis[v] = ++ n; while (v != u);
        do csz[v = go[v]] = n, dfs_tcp_1(v, 0), dfs_tcp_2(v, v, v); while (v != u);
    }
    for (; Q --; ) {
        int u = read_int(), v = read_int(), x, y;
        if (cid[u] != cid[v]) {
            x = y = -1;
        } else if (top[u] == top[v]) {
            int t = get_lca(u, v);
            x = dep[u] - dep[t], y = dep[v] - dep[t];
        } else {
            x = dep[u], u = top[u], y = dep[v], v = top[v];
            int x_ = x + vis[v] - vis[u] + (vis[u] < vis[v] ? 0 : csz[u]), y_ = y;
            y += vis[u] - vis[v] + (vis[v] < vis[u] ? 0 : csz[u]);
            if (max(x_, y_) < max(x, y) ||
                max(x_, y_) == max(x, y) && min(x_, y_) < min(x, y) ||
                max(x_, y_) == max(x, y) && min(x_, y_) == min(x, y) && x_ > y_) {
                x = x_, y = y_;
            }
        }
        write_int(x), write_char(' '), write_int(y), write_char('\n');
    }
    write_flush();
    return 0;
}