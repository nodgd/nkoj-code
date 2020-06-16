#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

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
inline void write_int64(i64 x) {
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

const int MAX_N = 1000000 + 5;

int N, M;
int tr_bro[MAX_N], tr_son[MAX_N];
int fath[MAX_N], depth[MAX_N], siz[MAX_N], son[MAX_N], anc[MAX_N];

int vn, ver[MAX_N];
struct GlobalNode {
    int fath, ls, rs, cnt;
    i64 val, sum, lazy;
} node[MAX_N];

void dfs_init_son(int u, int fa) {
    siz[u] = 1;
    depth[u] = depth[fa] + 1;
    for (int v = tr_son[u]; v; v = tr_bro[v]) {
        dfs_init_son(v, u);
        siz[u] += siz[v];
        son[u] = siz[son[u]] < siz[v] ? v : son[u];
    }
}
void global_update(int i);
int build_chain(int l, int r, int sum_siz) {
    int ss = 0;
    for (int i = l; i <= r; i ++) {
        int u = ver[i];
        int tmp = siz[u] - siz[son[u]];
        if ((ss += tmp) << 1 >= sum_siz) {
            if (l < i) {
                node[u].ls = build_chain(l, i - 1, ss - tmp);
                node[node[u].ls].fath = u;
            }
            if (i < r) {
                node[u].rs = build_chain(i + 1, r, sum_siz - ss);
                node[node[u].rs].fath = u;
            }
            global_update(u);
            node[u].cnt = r - l + 1;
            return u;
        }
    }
    return 0;
}
int build_global(int u) {
    for (int t = u; t; t = son[t]) {
        anc[t] = u;
        for (int v = tr_son[t]; v; v = tr_bro[v]) {
            if (v != son[t]) {
                int v_ = build_global(v);
                node[v_].fath = t;
            }
        }
    }
    int ss = vn = 0;
    for (int t = u; t; t = son[t]) {
        ver[++ vn] = t;
        ss += siz[t] - siz[son[t]];
    }
    return build_chain(1, vn, ss);
}

void global_update(int i) {
    node[i].sum = node[i].val + node[node[i].ls].sum + node[node[i].rs].sum;
}
void global_pushdown(int i) {
    i64 lz = node[i].lazy;
    node[i].lazy = 0;
    int s;
    if (s = node[i].ls) {
        node[s].val += lz;
        node[s].lazy += lz;
        node[s].sum += lz * node[s].cnt;
    }
    if (s = node[i].rs) {
        node[s].val += lz;
        node[s].lazy += lz;
        node[s].sum += lz * node[s].cnt;
    }
}
int get_lca(int u, int v) {
    while (anc[u] != anc[v]) {
        if (depth[anc[u]] > depth[anc[v]]) {
            u = fath[anc[u]];
        } else {
            v = fath[anc[v]];
        }
    }
    return depth[u] < depth[v] ? u : v;
}
void global_pushdown_all(int u) {
    vn = 0;
    for (int v = u; v; v = node[v].fath) {
        ver[++ vn] = v;
    }
    while (vn --) {
        global_pushdown(ver[vn]);
    }
}
void modify(int u, int x) {
    global_pushdown_all(u);
    for (int v = -1; u; v = u, u = node[u].fath) {
        if (v != node[u].ls) {
            node[u].val += x;
            node[u].sum += x;
            if (v = node[u].ls) {
                node[v].val += x;
                node[v].lazy += x;
                node[v].sum += 1ll * x * node[v].cnt;
            }
        }
        global_update(u);
    }
}
i64 query(int u) {
    global_pushdown_all(u);
    i64 res = 0;
    for (int v = -1; u; v = u, u = node[u].fath) {
        if (v != node[u].ls) {
            res += node[u].val;
            if (v = node[u].ls) {
                res += node[v].sum;
            }
        }
    }
    return res;
}
int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        node[i].val = read_int();
    }
    for (int i = 2; i <= N; i ++) {
        int fa = fath[i] = read_int();
        tr_bro[i] = tr_son[fa];
        tr_son[fa] = i;
    }
    dfs_init_son(1, 0);
    build_global(1);
    while (M --) {
        int op = read_int();
        int u = read_int();
        int v = read_int();
        int t = get_lca(u, v);
        if (op == 1) {
            int x = read_int();
            modify(u, x);
            modify(v, x);
            modify(t, -x);
            if (fath[t]) {
                modify(fath[t], -x);
            }
        } else {
            i64 res = query(u);
            res += query(v);
            res -= query(t);
            if (fath[t]) {
                res -= query(fath[t]);
            }
            write_int64(res);
            write_char('\n');
        }
    }
    write_flush();
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}