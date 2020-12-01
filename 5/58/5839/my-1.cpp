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

typedef __uint128_t u128;
const u128 v0 = (u128)0x5555555555555555 << 64 | (u128)0x5555555555555555ull;
const u128 v1 = (u128)0x3333333333333333 << 64 | (u128)0x3333333333333333ull;
const u128 v2 = (u128)0x0f0f0f0f0f0f0f0f << 64 | (u128)0x0f0f0f0f0f0f0f0full;
const u128 v3 = (u128)0x00ff00ff00ff00ff << 64 | (u128)0x00ff00ff00ff00ffull;
const u128 v4 = (u128)0x0000ffff0000ffff << 64 | (u128)0x0000ffff0000ffffull;
const u128 v5 = (u128)0x00000000ffffffff << 64 | (u128)0x00000000ffffffffull;
const u128 v6 = (u128)0x0000000000000000 << 64 | (u128)0xffffffffffffffffull;

inline int pop_count(register u128 u) {
    u = (u & v0) + (u >> 1 & v0);
    u = (u & v1) + (u >> 2 & v1);
    u = (u & v2) + (u >> 4 & v2);
    u = (u & v3) + (u >> 8 & v3);
    u = (u & v4) + (u >> 16 & v4);
    u = (u & v5) + (u >> 32 & v5);
    u = (u & v6) + (u >> 64 & v6);
    return u;
}

struct Bitset {
    u128 x[8];
    Bitset() {
        x[0] = 0, x[1] = 0, x[2] = 0, x[3] = 0,
        x[4] = 0, x[5] = 0, x[6] = 0, x[7] = 0;
    }
    inline void set(int i) {
        x[i >> 7] |= (u128)1 << (i & 127);
    }
    inline int get(int i) {
        return x[i >> 7] >> (i & 127) & 1;
    }
    void operator |= (const Bitset &b) {
        x[0] |= b.x[0], x[1] |= b.x[1];
        x[2] |= b.x[2], x[3] |= b.x[3];
        x[4] |= b.x[4], x[5] |= b.x[5];
        x[6] |= b.x[6], x[7] |= b.x[7];
    }
    inline int count() {
        return 
            pop_count(x[0]) + pop_count(x[1]) + 
            pop_count(x[2]) + pop_count(x[3]) +
            pop_count(x[4]) + pop_count(x[5]) +
            pop_count(x[6]) + pop_count(x[7]);
    }
};

const int MAX_N = 1000 + 5;
const int MAX_M = 200000 + 5;

int N, M, Q;
int E, elast[MAX_N], md[MAX_N];
int e[MAX_N][MAX_N], en[MAX_N];
Bitset es[MAX_N];
int q[MAX_N], qhead, qtail;
Bitset go[MAX_N][MAX_N];

void init_bfs(int st) {
    q[qhead = 0] = st, qtail = 1;
    Bitset vis;
    vis.set(st);
    go[st][0].set(st);
    int d_ = 0;
    while (qhead != qtail) {
        int u = q[qhead] & 1023;
        int d = q[qhead] >> 10;
        qhead ++;
        if (d != d_) go[st][d_ = d] = vis;
        d ++;
        for (register int *eu = e[u] + en[u], *eu0 = e[u]; eu != eu0; -- eu) {
            if (!vis.get(*eu)) {
                vis.set(*eu);
                q[qtail ++] = d << 10 | *eu;
            }
        }
    }
    md[st] = d_;
}

int main() {
    N = read_int();
    M = read_int();
    Q = read_int();
    for (int i = 1; i <= M; i ++) {
        int x = read_int();
        int y = read_int();
        if (!es[x].get(y)) {
            e[x][++ en[x]] = y;
            e[y][++ en[y]] = x;
            es[x].set(y);
            es[y].set(x);
        }
    }
    for (int i = 1; i <= N; i ++) {
        sort(e[i] + 1, e[i] + en[i] + 1);
    }
    for (int i = 1; i <= N; i ++) {
        init_bfs(i);
    }
    fprintf(stderr, "clock=%d\n", clock());
    while (Q --) {
        int k = read_int();
        Bitset vis;
        while (k --) {
            int v = read_int();
            int d = read_int();
            vis |= go[v][min(d, md[v])];
        }
        printf("%d\n", vis.count());
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}