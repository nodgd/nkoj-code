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
const int MAX_E = 400000 + 5;
const int INF32 = 1.05e9;

int N;
struct Point {
    int x, y, k, i;
    bool operator < (const Point &b) const {
        return x < b.x || x == b.x && i < b.i;
    }
} p[MAX_N];

int f[MAX_N], E, elast[MAX_N];
struct Edge {
    int y, z, next;
} e[MAX_E];
int dis[MAX_N];

void add_edge(int x, int y, int z) {
    e[++ E].y = y;
    e[E].z = z;
    e[E].next = elast[x];
    elast[x] = E;
}
int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        p[i].x = read_int();
        p[i].y = read_int();
        p[i].k = read_int();
        p[i].i = i;
    }
    sort(p + 1, p + 1 + N);
    for (int i = 1, j; i <= N; i ++) {
        for (f[i] = i; (j = f[i] - 1) >= 1 && p[j].x >= p[i].x - p[i].k; f[i] = f[j]) {
            add_edge(p[i].i, p[j].i, p[i].x - p[j].x);
        }
    }
    for (int i = N, j; i >= 1; i --) {
        for (f[i] = i; (j = f[i] + 1) <= N && p[j].x <= p[i].x + p[i].k; f[i] = f[j]) {
            add_edge(p[i].i, p[j].i, p[j].x - p[i].x);
        }
    }
    for (int i = 1; i <= N; i ++) {
        swap(p[i].x, p[i].y);
    }
    sort(p + 1, p + 1 + N);
    for (int i = 1, j; i <= N; i ++) {
        for (f[i] = i; (j = f[i] - 1) >= 1 && p[j].x >= p[i].x - p[i].k; f[i] = f[j]) {
            add_edge(p[i].i, p[j].i, p[i].x - p[j].x);
        }
    }
    for (int i = N, j; i >= 1; i --) {
        for (f[i] = i; (j = f[i] + 1) <= N && p[j].x <= p[i].x + p[i].k; f[i] = f[j]) {
            add_edge(p[i].i, p[j].i, p[j].x - p[i].x);
        }
    }
    for (int i = 1; i <= N; i ++) {
        dis[i] = INF32;
    }
    dis[1] = 0;
    priority_queue<pair<int,int>> pq;
    pq.push(make_pair(0, 1));
    while (!pq.empty()) {
        pair<int,int> tmp = pq.top();
        pq.pop();
        int u = tmp.second;
        if (dis[u] != -tmp.first) continue;
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (dis[v] > dis[u] + e[j].z) {
                dis[v] = dis[u] + e[j].z;
                pq.push(make_pair(-dis[v], v));
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", dis[i] < INF32 ? dis[i] : -1, i < N ? ' ' : '\n');
    }
    return 0;
}