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

int N, M;
vector<int> e[MAX_N], q[MAX_N], s[MAX_N];
int ans[MAX_N], vis[MAX_N], lev[MAX_N];

int main() {
    N = read_int(), M = read_int();
    for (int i = 1; i <= M; i ++) {
        int x = read_int(), y = read_int();
        e[x].push_back(y);
        e[y].push_back(x);
    }
    
    q[0].push_back(N);
    for (int k = N, l = 0; k; ) {
        for (; l && q[l].empty(); l --);
        assert(q[l].size());
        int u = q[l].back();
        q[l].pop_back();
        if (vis[u]) continue;
        vis[u] = k; 
        ans[k --] = u;
        int x = 0;
        for (int v: e[u]) {
            if (!vis[v]) {
                l = max(l, ++ lev[v]);
                q[lev[v]].push_back(v);
            } else if (!x || vis[x] > vis[v]) {
                x = v;
            }
        }
        s[x].push_back(u);
    }
    for (int x = 1; x <= N; x ++) {
        if (s[x].empty()) continue;
        for (int v: e[x]) {
            if (vis[v] > vis[x]) {
                lev[v] = -x;
            }
        }
        for (int u: s[x]) {
            for (int v: e[u]) {
                if (vis[v] > vis[x] && lev[v] != -x) {
                    printf("No\n");
                    fprintf(stderr, "clock=%d\n", clock());
                    return 0;
                }
            }
        }
    }

    printf("Yes\n");
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", ans[i], i < N ? ' ' : '\n');
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}