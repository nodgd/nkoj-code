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
inline void write_string(const char* s) {
    for (; *s; write_char(*s ++));
}

typedef unsigned long long u64;
const int MAX_N = 100000 + 5;
const int MAX_M = 500000 + 5;

int N, M, Q, ans;
int elast[MAX_N], vis[MAX_N];
struct Edge {
    int y, next;
} e[MAX_M << 1];
u64 ez[MAX_M], f[MAX_N], b[64], n;

inline u64 rand64() {
    static u64 x = 0x23336666, y = 0x2b2b740740, t = 0;
    t = x, x = y;
    y ^= y << 15;
    y ^= y >> 7;
    y ^= y << 41;
    y ^= 0x199719971997 & t;
    return y ? y : rand64();
}

void dfs1(int u, int fa) {
    vis[u] = 1;
    for (int j = elast[u], v; j; j = e[j].next) {
        if (!vis[v = e[j].y]) {
            dfs1(v, u);
        } else if (v != fa && !ez[j >> 1]) {
            ez[j >> 1] = rand64();
            f[u] ^= ez[j >> 1];
            f[v] ^= ez[j >> 1];
        }
    }
}
void dfs2(int u, int fa) {
    vis[u] = 2;
    for (int j = elast[u], v; j; j = e[j].next) {
        if (vis[v = e[j].y] != 2) {
            dfs2(v, u);
            ez[j >> 1] = f[v];
            f[u] ^= f[v];
        }
    }
}

int main() {
    N = read_int(), M = read_int();
    for (int i = 1, j = 2; i <= M; i ++) {
        int x = read_int(), y = read_int();
        e[j].y = y, e[j].next = elast[x], elast[x] = j ++;
        e[j].y = x, e[j].next = elast[y], elast[y] = j ++;
    }
    dfs1(1, 0);
    dfs2(1, 0);
    for (Q = read_int(); Q --; ) {
        int k = read_int(), res = 1;
        for (int i = 0; i < k; i ++) {
            u64 &t = b[i] = ez[read_int() ^ ans];
            if (!res) continue;
            for (int j = 0; j < i; j ++) {
                t = min(t, t ^ b[j]);
            }
            res &= t != 0;
        }
        write_string(res ? "Connected\n" : "Disconnected\n");
        ans += res;
    }
    write_flush();
    return 0;
}