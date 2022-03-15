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

const int MAX_N = 200000 + 5;
const int INF32 = 1e9;

int N, D;
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
int f[MAX_N], g[MAX_N];

void dfs(int u, int fa) {
    vector<int> gv;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dfs(v, u);
            f[u] += f[v];
            gv.push_back(g[v] + 1);
        }
    }
    sort(gv.begin(), gv.end(), greater<int>());
    for (; gv.size() >= 2 && gv.back() + gv[gv.size() - 2] < D; gv.pop_back(), f[u] --);
    g[u] = gv.size() ? gv.back() : INF32;
    if (g[u] >= D) f[u] ++, g[u] = 0;
}

int main() {
    N = read_int(), D = read_int();
    D = min(D, N);
    for (int x = 2, j = 1; x <= N; x ++) {
        int y = read_int() + 1;
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    dfs(1, 0);
    printf("%d\n", f[1]);
    return 0;
}