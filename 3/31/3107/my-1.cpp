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

const int MAX_N = 10000 + 5;
const int MAX_M = 200000 + 5;

int N, M, st, en;
vector<int> e[MAX_N], er[MAX_N];
int vis[MAX_N], dis[MAX_N];
queue<int> q;

void bfs1() {
    q.push(en), vis[en] |= 2;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v: er[u]) {
            if (~vis[v] & 2) {
                vis[v] |= 2;
                q.push(v);
            }
        }
    }
}
int bfs2() {
    if (~vis[st] & 4) return -1;
    q.push(st), dis[st] = 1;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v: e[u]) {
            if ((vis[v] & 4) && !dis[v]) {
                dis[v] = dis[u] + 1;
                if (v == en) return dis[v] - 1;
                q.push(v);
            }
        }
    }
    return -1;
}
int main() {
    N = read_int(), M = read_int();
    for (int i = 1; i <= M; i ++) {
        int x = read_int(), y = read_int();
        e[x].push_back(y);
        er[y].push_back(x);
    }
    st = read_int(), en = read_int();
    bfs1();
    for (int u = 1; u <= N; u ++) {
        int t = 1;
        for (int v: e[u]) t &= vis[v] >> 1 & 1;
        vis[u] |= t << 2;
    }
    printf("%d\n", bfs2());
    return 0;
}