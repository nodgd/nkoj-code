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

const int MAX_N = 500000 + 5;
const int MAX_SEG = 1 << 20 | 5;
const int INF32 = 1e9;

int N, M;
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
int fath[MAX_N], ins[MAX_N], val[MAX_N];
int n, v[MAX_N];

void dfs_init(int u, int fa) {
    fath[u] = fa;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dfs_init(v, u);
        }
    }
}
void dfs(int u, int fa) {
    if (ins[u]) v[++ n] = val[u];
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dfs(v, u);
        }
    }
}

int main() {
    N = read_int();
    for (int i = 1, j = 2; i < N; i ++) {
        int x = read_int(), y = read_int();
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    dfs_init(1, 0);
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        int op = read_int(), u = read_int();
        ins[u] ^= 1;
        for (int v = u; v; v = fath[v]) {
            val[v] += op == 1 ? 1 : -1;
        }
        n = 0;
        dfs(1, 0);
        sort(v + 1, v + 1 + n);
        // for (int j = 1; j <= n; j ++) {
        //     printf("%d,", v[j]);
        // }
        // printf("\n");
        int l = 0, r = n;
        while (l < r) {
            int mid = l + r + 1 >> 1;
            if (v[mid] <= n - mid) {
                l = mid;
            } else {
                r = mid - 1;
            }
        }
        printf("%d\n", n - r);
    }
    return 0;
}