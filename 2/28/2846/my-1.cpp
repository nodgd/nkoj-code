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
const int INF32 = 2e9;

int N;
int elast[MAX_N];
struct Edge {
    int y, z, next;
} e[MAX_N << 1];
int ans, f[MAX_N][2];

void dp(int u, int fa) {
    f[u][0] = 0;
    f[u][1] = -INF32;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fa) {
            dp(v, u);
            int t0 = max(f[v][1] + e[j].z, f[v][0]);
            f[u][0] += t0;
            f[u][1] = max(f[u][1], f[v][0] + e[j].z - t0);
        }
    }
    f[u][1] += f[u][0];
}

int main() {
    N = read_int();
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
    for (int i = 1; i <= N; i ++) {
        dp(i, 0);
        ans = max(ans, f[i][0]);
    }
    printf("%d\n", ans);
    return 0;
}