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
const int MAX_M = 400000 + 5;
const int INF32 = 1e9;

int N, M;
int ey[MAX_M], ez[MAX_M], enext[MAX_M], elast[MAX_N];
int dis[MAX_N][55];

int main() {
    N = read_int(), M = read_int();
    for (int i = 1, j = 1; i <= M; i ++) {
        int x = read_int(), y = read_int(), z = read_int();
        ey[j] = y, ez[j] = z, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, ez[j] = z, enext[j] = elast[y], elast[y] = j ++;
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 0; j <= 50; j ++) {
            dis[i][j] = INF32;
        }
    }
    dis[1][0] = 0;
    priority_queue<pair<int,int>> pq;
    pq.push(make_pair(-0, 1 << 6));
    while (!pq.empty()) {
        int u = pq.top().second >> 6;
        int s = pq.top().second & 63;
        pq.pop();
        if (s == 0) {
            for (int j = elast[u]; j; j = enext[j]) {
                int v = ey[j], w = ez[j], d = dis[u][0] + w * w;
                if (dis[v][w] > d) {
                    dis[v][w] = dis[u][0];
                    pq.push(make_pair(-dis[v][w], v << 6 | w));
                }
            }
        } else {
            for (int j = elast[u]; j; j = enext[j]) {
                int v = ey[j], w = ez[j], d = dis[u][s] + (s + w) * (s + w);
                if (dis[v][0] > d) {
                    dis[v][0] = d;
                    pq.push(make_pair(-dis[v][0], v << 6));
                }
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        int res = dis[i][0] == INF32 ? -1 : dis[i][0];
        printf("%d%c", res, i < N ? ' ' : '\n');
    }
    return 0;
}