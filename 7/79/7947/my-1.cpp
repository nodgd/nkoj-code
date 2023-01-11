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

const int MAX_N = 1000000 + 5;

int N, C, X, Xc;
int elast[MAX_N], deg[MAX_N], cnt[MAX_N];
int n;
vector<int> p[MAX_N];
struct Edge {
    int y, next;
} e[MAX_N << 1];

void dfs1(int u, int fa) {
    int mc = 0;
    cnt[u] = deg[u];
    for (int j = elast[u], v; j; j = e[j].next) {
        if ((v = e[j].y) != fa) {
            dfs1(v, u);
            cnt[u] += cnt[v];
            mc = max(mc, cnt[v]);
        }
    }
    if (u > 1) mc = max(mc, C - cnt[u]);
    if (Xc > mc) Xc = mc, X = u;
}
void dfs2(int u, int fa, vector<int> &p) {
    if (deg[u]) p.push_back(u);
    for (int j = elast[u], v; j; j = e[j].next) {
        if ((v = e[j].y) != fa) {
            dfs2(v, u, p);
        }
    }
}

int main() {
    N = read_int();
    if (N == 1) printf("0\n"), exit(0);
    if (N == 2) printf("1\n1 2\n"), exit(0);
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int(), y = read_int();
        e[j].y = y, e[j].next = elast[x], elast[x] = j ++;
        e[j].y = x, e[j].next = elast[y], elast[y] = j ++;
        deg[x] ++, deg[y] ++;
    }
    for (int i = 1; i <= N; i ++) {
        C += deg[i] = deg[i] == 1;
    }
    Xc = N + 1;
    dfs1(1, 0);
    for (int j = elast[X], v; j; j = e[j].next) {
        dfs2(v = e[j].y, X, p[++ n]);
    }
    priority_queue<pair<int,int>> pq;
    for (int i = 1; i <= n; i ++) {
        pq.push(make_pair((int)p[i].size(), i));
    }
    printf("%d\n", C + 1 >> 1);
    while (pq.size() >= 2) {
        int i = pq.top().second;
        pq.pop();
        int j = pq.top().second;
        pq.pop();
        printf("%d %d\n", p[i].back(), p[j].back());
        p[i].pop_back();
        p[j].pop_back();
        if (p[i].size()) pq.push(make_pair((int)p[i].size(), i));
        if (p[j].size()) pq.push(make_pair((int)p[j].size(), j));
    }
    if (pq.size()) {
        int i = pq.top().second;
        printf("%d %d\n", p[i].back(), X);
    }
    return 0;
}