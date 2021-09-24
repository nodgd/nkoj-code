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

using namespace std;

const int MAX_N = 100000 + 5;

int N, K, ans;
int f[MAX_N];
vector<int> son[MAX_N];

void dfs(int u, int fa) {
    f[u] = 1;
    for (int v: son[u]) {
        dfs(v, u);
        f[u] = max(f[u], f[v] + 1);
    }
    if (u != 1 && fa != 1 && f[u] == K) {
        ans ++;
        f[u] = 0;
    }
}

int main() {
    N = read_int(), K = read_int();
    ans += read_int() != 1;
    for (int i = 2; i <= N; i ++) {
        int fa = read_int();
        son[fa].push_back(i);
    }
    dfs(1, 0);
    printf("%d\n", ans);
    return 0;
}