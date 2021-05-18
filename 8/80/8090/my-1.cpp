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
const int MAX_M = 400000 + 5;
const int INF32 = 1e9;

int N, M, K;
struct Edge {
    int x, y, z;
    inline bool operator < (const Edge &e) const {
        return z < e.z;
    }
} e[MAX_M];
int ey[MAX_N], ez[MAX_N], enext[MAX_N], elast[MAX_N];
int ver[MAX_N], dis[MAX_N];
priority_queue<int> ans;

int main() {
    N = read_int(), M = read_int(), K = read_int();
    for (int i = 1; i <= M; i ++) {
        e[i].x = read_int(), e[i].y = read_int(), e[i].z = read_int();
    }
    if (M > K) {
        sort(e + 1, e + 1 + M);
        M = K;
        for (int i = 1, j = 1; i <= M; i ++) {
            ver[j ++] = e[i].x, ver[j ++] = e[i].y;
        }
        sort(ver + 1, ver + 1 + K + K);
        N = unique(ver + 1, ver + 1 + K + K) - ver - 1;
        for (int i = 1; i <= M; i ++) {
            e[i].x = lower_bound(ver + 1, ver + 1 + N, e[i].x) - ver;
            e[i].y = lower_bound(ver + 1, ver + 1 + N, e[i].y) - ver;
        }
    }
    for (int i = 1, j = 1; i <= M; i ++) {
        ey[j] = e[i].y, ez[j] = e[i].z, enext[j] = elast[e[i].x], elast[e[i].x] = j ++;
        ey[j] = e[i].x, ez[j] = e[i].z, enext[j] = elast[e[i].y], elast[e[i].y] = j ++;
    }
    for (int s = 1; s <= N; s ++) {
        for (int i = 1; i <= N; i ++) {
            dis[i] = INF32;
        }
        dis[s] = 0;
        priority_queue<pair<int,int>> pq;
        pq.push(make_pair(-0, s));
        while (!pq.empty()) {
            int u = pq.top().second, d = -pq.top().first;
            pq.pop();
            if (d != dis[u]) continue;
            for (int j = elast[u], v; j; j = enext[j]) {
                if (dis[v = ey[j]] > dis[u] + ez[j]) {
                    dis[v] = dis[u] + ez[j];
                    pq.push(make_pair(-dis[v], v));
                }
            }
        }
        for (int i = s + 1; i <= N; i ++) {
            if (i != s && dis[i] < INF32) {
                ans.push(dis[i]);
            }
        }
        for (; ans.size() > K; ans.pop());
    }
    printf("%d\n", ans.top());
    return 0;
}
