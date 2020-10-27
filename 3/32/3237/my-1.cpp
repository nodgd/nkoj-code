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
inline void write_i64(i64 x) {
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

int N, K, U;
i64 ans[MAX_N], now_ans, dis[2][MAX_N];
int elast[MAX_N], siz[MAX_N];
struct Edge {
    int y, z, next;
} e[MAX_N << 1];

void dfs1(int u, int fa) {
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fa) {
            dfs1(v, u);
            now_ans += (siz[v] == 0 ? 0 : siz[v] == K ? 1 : 2) * e[j].z;
            siz[u] += siz[v];
        }
    }
}
void dfs2(int u, int fa) {
    ans[u] = now_ans;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fa) {
            now_ans += (siz[v] == 0 ? 1 : siz[v] == K ? -1 : 0) * e[j].z;
            dfs2(v, u);
            now_ans -= (siz[v] == 0 ? 1 : siz[v] == K ? -1 : 0) * e[j].z;
        }
    }
}
void dfs3(int u, int fa, int k) {
    U = dis[k][U] < dis[k][u] ? u : U;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fa) {
            dis[k][v] = dis[k][u] + ((siz[v] <= siz[u] ? siz[v] : K - siz[u]) ? e[j].z : 0);
            dfs3(v, u, k);
        }
    }
}

int main() {
    N = read_int();
    K = read_int();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int();
        int y = read_int();
        int z = read_int();
        e[j].y = y;
        e[j].z = z;
        e[j].next = elast[x];
        elast[x] = j ++;
        e[j].y = x;
        e[j].z = z;
        e[j].next = elast[y];
        elast[y] = j ++;
    }
    for (int i = 1; i <= K; i ++) {
        int u = read_int();
        siz[u] ++;
    }
    dfs1(1, 0);
    dfs2(1, 0);
    dfs3(1, 0, 0);
    int A = U;
    dis[0][A] = 0;
    U = 0;
    dfs3(A, 0, 0);
    int B = U;
    U = 0;
    dfs3(B, 0, 1);
    for (int i = 1; i <= N; i ++) {
        i64 res = ans[i] - max(dis[0][i], dis[1][i]);
        write_i64(res), write_char('\n');
    }
    write_flush();
    return 0;
}