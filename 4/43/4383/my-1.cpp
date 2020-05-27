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

const int MAX_N = 30000 + 5;
const int MAX_M = 60000 + 5;
const int INF32 = 999999999;

int N, M, K;
int elast[MAX_N], dis[MAX_N], pre[MAX_N];
struct Edge {
    int y, z, next;
} e[MAX_M << 1];
int vis[MAX_N], size[MAX_N], gc;
int m, step[MAX_N], f[MAX_N][2], ans[2];

void dfs_lex(int u) {
    vis[u] = 1;
    vector<int> js;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (dis[v] == dis[u] + e[j].z && !vis[v]) {
            js.push_back(j);
        }
    }
    sort(js.begin(), js.end(), [&] (int i, int j) {
        return e[i].y < e[j].y;
    });
    for (int j: js) {
        int v = e[j].y;
        if (!vis[v]) {
            pre[v] = j;
            dfs_lex(v);
        }
    }
}
void dijkstra() {
    for (int i = 2; i <= N; i ++) {
        dis[i] = INF32;
    }
    priority_queue<pair<int,int>> pq;
    pq.push(make_pair(-0, 1));
    while (pq.size()) {
        int u = pq.top().second;
        int d = -pq.top().first;
        pq.pop();
        if (d != dis[u]) {
            continue;
        }
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (dis[v] > dis[u] + e[j].z) {
                dis[v] = dis[u] + e[j].z;
                pq.push(make_pair(-dis[v], v));
            }
        }
    }
    dfs_lex(1);
    for (int i = 1; i <= N; i ++) {
        elast[i] = 0;
        vis[i] = 0;
    }
    for (int i = 2; i <= N; i ++) {
        int j = pre[i];
        int x = e[j ^ 1].y, y = e[j].y;
        e[j].next = elast[x];
        elast[x] = j;
        e[j ^ 1].next = elast[y];
        elast[y] = j ^ 1;
    }
}

void dfs_find_gc(int u, int fa, int n) {
    int ms = 0;
    size[u] = 1;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (!vis[v] && v != fa) {
            dfs_find_gc(v, u, n);
            size[u] += size[v];
            ms = max(ms, size[v]);
        }
    }
    ms = max(ms, n - size[u]);
    gc = ms << 1 <= n ? u : gc;
}
inline void update(int x[], int x0, int x1) {
    if (x[0] < x0) {
        x[0] = x0;
        x[1] = x1;
    } else if (x[0] == x0) {
        x[1] += x1;
    }
}
void dfs_collect(int u, int fa, int d, int s) {
    if (s > K) {
        return;
    }
    update(ans, f[K - s][0] + d, f[K - s][1]);
    dis[++ m] = d;
    step[m] = s;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (!vis[v] && v != fa) {
            dfs_collect(v, u, d + e[j].z, s + 1);
        }
    }
}
void solve(int u, int n) {
    if (n < K) {
        return;
    }
    dfs_find_gc(u, 0, n);
    vis[u = gc] = 1;
    m = 0, f[0][1] = 1;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (!vis[v]) {
            int mm = m;
            dfs_collect(v, u, e[j].z, 1);
            for (int k = mm + 1; k <= m; k ++) {
                update(f[step[k]], dis[k], 1);
            }
        }
    }
    for (int i = 1; i <= m; i ++) {
        f[step[i]][0] = f[step[i]][1] = 0;
    }
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (!vis[v]) {
            solve(v, size[v] < size[u] ? size[v] : n - size[u]);
        }
    }
}

int main() {
    N = read_int();
    M = read_int();
    K = read_int() - 1;
    for (int i = 1, j = 2; i <= M; i ++) {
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
    dijkstra();
    solve(1, N);
    printf("%d %d\n", ans[0], ans[1]);
    return 0;
}