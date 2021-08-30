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

int N;
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
int siz[MAX_N], dep[MAX_N];
vector<int> son[MAX_N];
long long ans;

bool cmp_by_siz(int i, int j) {
    return siz[i] > siz[j];
}
void dfs1(int u, int fa) {
    siz[u] = 1;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            son[u].push_back(v);
            dep[v] = dep[u] + 1;
            dfs1(v, u);
            siz[u] += siz[v];
        }
    }
    sort(son[u].begin(), son[u].end(), cmp_by_siz);
}
void dfs2(int u, int d) {
    ans += d - dep[u];
    for (int j = 0; j < (int) son[u].size(); j ++) {
        dfs2(son[u][j], ++ d);
    }
    reverse(son[u].begin(), son[u].end());
}

int main() {
    N = read_int();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int(), y = read_int();
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    dfs1(1, 0);
    ans = 0, dfs2(1, 0);
    printf("%lld ", ans);
    ans = 0, dfs2(1, 0);
    printf("%lld\n", ans);
    return 0;
}