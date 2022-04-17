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

const int MAX_N = 1000000 + 5;
const int MAX_M = 4000000 + 5;

int N, M;
int E, elast[MAX_N][2], deg[MAX_N];
struct Edge {
    int y, next;
} e[MAX_M << 1];
char vis[MAX_M];

inline void add_edge(int x, int y, int z) {
    e[E].y = y, e[E].next = elast[x][z], elast[x][z] = E ++;
    e[E].y = x, e[E].next = elast[y][z], elast[y][z] = E ++;
}
void dfs_euler(int u, int pz) {
    for (int &jj = elast[u][pz], j; j = jj; jj = e[jj].next) {
        if (!vis[j >> 1]) {
            vis[j >> 1] = '?';
            dfs_euler(e[j].y, pz);
            vis[j >> 1] = '0' + (~j & 1);
        }
    }
    for (int &jj = elast[u][pz ^ 1], j; j = jj; jj = e[jj].next) {
        if (!vis[j >> 1]) {
            vis[j >> 1] = '?';
            dfs_euler(e[j].y, pz ^ 1);
            vis[j >> 1] = '0' + (~j & 1);
        }
    }
}

int main() {
    N = read_int(), M = read_int(), E = 2;
    for (int i = 1; i <= M; i ++) {
        int x = read_int(), y = read_int(), z = read_int() - 1;
        deg[x] ++, deg[y] ++;
        add_edge(x, y, z);
    }
    for (int i = 1; i <= N; i ++) {
        if (deg[i] & 1) {
            add_edge(N + 1, i, 0);
        }
    }
    for (int i = N + 1; i >= 1; i --) {
        dfs_euler(i, 0);
    }
    // dfs_euler(N + 1, 0);
    for (int i = 1; i <= M; i ++) {
        write_char(vis[i]);
    }
    write_char('\n'), write_flush();
    return 0;
}