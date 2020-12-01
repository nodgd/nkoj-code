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
int md[MAX_N], dis[MAX_N][MAX_N];
Bitset go[MAX_N][MAX_N];

int main() {
    N = read_int();
    M = read_int();
    Q = read_int();
    for (int i = 1; i <= N; i ++) {
        for (register int j = 1; j <= N; j ++) {
            dis[i][j] = 1023;
        }
    }
    for (int i = 1; i <= M; i ++) {
        int x = read_int();
        int y = read_int();
        dis[x][y] = dis[y][x] = 1;
    }
    for (int k = 1; k <= N; k ++) {
        for (int i = 1; i <= N; i ++) {
            register int *di = dis[i] + N;
            register int *dk = dis[k] + N;
            register const int *di0 = dis[i];
            register const int dik = dis[i][k];
            while (di != di0) {
                *di = min(*di, dik + *dk);
                di --, dk --;
            }
        }
    }
    for (register int i = 1; i <= N; i ++) {
        for (register int j = 1; j <= N; j ++) {
            register int d = dis[i][j];
            go[i][d].set(j);
            md[i] = max(md[i], d);
        }
        for (register int d = 1; d <= md[i]; d ++) {
            go[i][d] |= go[i][d - 1];
        }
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