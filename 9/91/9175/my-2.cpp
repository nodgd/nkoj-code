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

typedef long long i64;
const int MAX_N = 100000 + 5;

int T, N, M;
struct Edge {
    int y, next;
} e[MAX_N << 1];
int elast[MAX_N], siz[MAX_N], gc, moth[MAX_N], lev[MAX_N];
int disg[20][MAX_N], *cntg[MAX_N], *cntm[MAX_N];

void dfs_gc(int u, int fa, int n) {
    int ms = 0;
    siz[u] = 1;
    for (int j = elast[u], v; j; j = e[j].next) {
        if (!moth[v = e[j].y] && v != fa) {
            dfs_gc(v, u, n);
            siz[u] += siz[v];
            ms = max(ms, siz[v]);
        }
    }
    ms = max(ms, n - siz[u]);
    if (ms << 1 <= n) gc = u;
}
void dfs_dis(int u, int fa, int d, int* dis, int* cnt) {
    if (dis) dis[u] = d;
    cnt[d] ++;
    for (int j = elast[u], v; j; j = e[j].next) {
        if (!moth[v = e[j].y] && v != fa) {
            dfs_dis(v, u, d + 1, dis, cnt);
        }
    }
}
int* alloc_array(int n) {
    int *p = new int[n + 1];
    for (int i = 0; i <= n; i ++) p[i] = 0;
    return p;
}
void build_conq(int u, int mo, int n) {
    gc = 0, dfs_gc(u, 0, n);
    if (mo != -1) {
        cntm[gc] = alloc_array(n);
        dfs_dis(u, mo, 1, NULL, cntm[gc]);
    }
    u = gc, moth[u] = mo;
    lev[u] = mo == -1 ? 0 : lev[mo] + 1;
    cntg[u] = alloc_array(n);
    dfs_dis(u, 0, 0, disg[lev[u]], cntg[u]);
    for (int j = elast[u], v; j; j = e[j].next) {
        if (!moth[v = e[j].y]) {
            build_conq(v, u, siz[v] < siz[u] ? siz[v] : n - siz[u]);
        }
    }
    siz[u] = n;
}
int query(int u, int d) {
    int res = d <= siz[u] ? cntg[u][d] : 0;
    for (int x = u, y; (y = moth[x]) != -1; x = moth[x]) {
        int d1 = d - disg[lev[y]][u];
        if (0 <= d1 && d1 <= siz[y]) res += cntg[y][d1];
        if (0 <= d1 && d1 <= siz[x]) res -= cntm[x][d1];
    }
    return res;
}

int main() {
    for (T = read_int(); T --; ) {
        N = read_int(), M = read_int();
        for (int i = 1, j = 2; i < N; i ++) {
            int x = read_int(), y = read_int();
            e[j].y = y, e[j].next = elast[x], elast[x] = j ++;
            e[j].y = x, e[j].next = elast[y], elast[y] = j ++;
        }
        build_conq(1, -1, N);
        for (int i = 1; i <= M; i ++) {
            int x = read_int(), d = read_int();
            write_int(query(x, d)), write_char('\n');
        }
        for (int i = 1; i <= N; i ++) {
            elast[i] = 0, moth[i] = 0;
            delete[] cntg[i], cntm[i];
            cntg[i] = cntm[i] = NULL;
        }
    }
    write_flush();
    return 0;
}