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

typedef long long i64;

const int MAX_N = 200000 + 5;

int N;
int siz[MAX_N], elast[MAX_N];
struct Edge {
    int y, next;
} e[MAX_N << 1];
i64 f[MAX_N], g[MAX_N];

void dp_inside(int u, int fa) {
    siz[u] = 1;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fa) {
            dp_inside(v, u);
            siz[u] += siz[v];
            f[u] += f[v] + siz[v];
        }
    }
}
void dp_outside(int u, int fa) {
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fa) {
            g[v] = f[u] - (f[v] + siz[v]) + g[u] + N - siz[v];
            dp_outside(v, u);
        }
    }
}

int main() {
    N = read_int();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int();
        int y = read_int();
        e[j].y = y;
        e[j].next = elast[x];
        elast[x] = j ++;
        e[j].y = x;
        e[j].next = elast[y];
        elast[y] = j ++;
    }
    dp_inside(1, 0);
    dp_outside(1, 0);
    i64 ans = 0;
    for (int i = 1; i <= N; i ++) {
        ans = max(ans, f[i] + g[i] + N);
    }
    printf("%lld\n", ans);
    return 0;
}