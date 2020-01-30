#include <stdio.h>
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

const int MAX_N = 800 + 5;
const int MAX_E = 3000 + 5;
const int INF32 = 999999999;

int N, M, K;
int ey[MAX_E], ez[MAX_E], enext[MAX_E], elast[MAX_N];
int a[MAX_N], dis[MAX_N];

void dijkstra(int st) {
    for (int j = 1; j <= N; j ++) {
        dis[j] = INF32;
    }
    dis[st] = 0;
    priority_queue<pair<int, int>> pq;
    pq.push(make_pair(0, st));
    while (pq.size()) {
        auto tmp = pq.top();
        int u = tmp.second;
        pq.pop();
        if (-tmp.first != dis[u]) {
            continue;
        }
        for (int j = elast[u]; j; j = enext[j]) {
            int v = ey[j], w = ez[j];
            if (dis[v] > dis[u] + w) {
                dis[v] = dis[u] + w;
                pq.push(make_pair(-dis[v], v));
            }
        }
    }
}

int main() {
    K = read_int();
    N = read_int();
    M = read_int();
    for (int i = 1; i <= K; i ++) {
        int x = read_int();
        a[x] ++;
    }
    for (int i = 1, j = 1; i <= M; i ++) {
        int x = read_int();
        int y = read_int();
        int z = read_int();
        ey[j] = y;
        ez[j] = z;
        enext[j] = elast[x];
        elast[x] = j ++;
        ey[j] = x;
        ez[j] = z;
        enext[j] = elast[y];
        elast[y] = j ++;
    }
    int ans = INF32;
    for (int i = 1; i <= N; i ++) {
        dijkstra(i);
        int res = 0;
        for (int j = 1; j <= N; j ++) {
            res += a[j] * dis[j];
        }
        ans = ans > res ? res : ans;
    }
    printf("%d\n", ans);
    return 0;
}