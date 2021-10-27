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

const int MAX_N = 100000 + 5;

int N, M, ne, ans;
vector<int> e[MAX_N];
int vis[MAX_N];

void dfs(int u) {
    vis[u] = 1, ne = u + 1;
    sort(e[u].begin(), e[u].end());
    for (int v: e[u]) {
        if (!vis[v]) {
            for (; ne < v; ans ++, dfs(ne));
            if (v == ne) dfs(ne);
        }
    }
}

int main() {
    for (int T = read_int(); T --; ) {
        N = read_int(), M = read_int();
        for (int i = 1; i <= M; i ++) {
            int x = read_int(), y = read_int();
            e[x].push_back(y);
            e[y].push_back(x);
        }
        ans = 0, ne = 1;
        for (ne = 1; ne <= N;) {
            ans += ne > 1;
            dfs(ne);
        }
        printf("%d\n", ans);
        for (int i = 1; i <= N; i ++) {
            vis[i] = 0;
            e[i].clear();
        }
    }
    return 0;
}