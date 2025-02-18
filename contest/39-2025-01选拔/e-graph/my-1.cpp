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
vector<int> e[MAX_N];
priority_queue<pair<int,int>> pq;
int ans[MAX_N], vis[MAX_N], lev[MAX_N];

int main() {
    N = read_int(), M = read_int();
    for (int i = 1; i <= M; i ++) {
        int x = read_int(), y = read_int();
        e[x].push_back(y);
        e[y].push_back(x);
    }
    for (int i = 1; i <= N; i ++) {
        sort(e[i].begin(), e[i].end());
    }
    
    pq.push(make_pair(0, N));
    for (int k = N; pq.size(); ) {
        int u = pq.top().second;
        pq.pop();
        if (vis[u]) continue;
        vis[u] = k; 
        ans[k --] = u;
        int x = 0;
        for (int v: e[u]) {
            if (!vis[v]) {
                pq.push(make_pair(++ lev[v], v));
            } else if (!x || vis[x] > vis[v]) {
                x = v;
            }
        }
        for (int v: e[u]) {
            if (vis[v] && v != x) {
                auto it = lower_bound(e[x].begin(), e[x].end(), v);
                if (it == e[x].end() || *it != v) {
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