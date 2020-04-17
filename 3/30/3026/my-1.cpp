#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    if (rp == rt) {
        rt = rb + fread(rb, 1, BUFFER_SIZE, stdin);
        rp = rb;
    }
    return rp == rt ? -1 : *rp ++;
}
inline bool read_eof() {
    char ch = read_char();
    while (ch == ' ' || ch == '\n') {
        ch = read_char();
    }
    if (ch == -1) {
        return true;
    } else {
        rp --;
        return false;
    }
}
inline int read_int() {
    int x = 0;
    char ch = read_char(), flag = 0;
    while (ch != -1 && ch != '-' && (ch < '0' || ch > '9')) {
        ch = read_char();
    }
    if (ch == -1) {
        return 0;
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

const int MAX_N = 1000 + 5;
const int MAX_V = 2000000 + 5;
const int MAX_E = 6000000 + 5;
const int INF32 = 1999999999 + 999;

int N, M;
int S, T, E;
int elast[MAX_V], dis[MAX_V];
struct Edge {
    int y, d, next;
} e[MAX_E];

inline void add_edge(int x, int y, int d) {
    e[++ E].y = y;
    e[E].d = d;
    e[E].next = elast[x];
    elast[x] = E;
}

int main() {
    while (!read_eof()) {
        N = read_int();
        M = read_int();
        #define id(i,j) ((i - 1) * (M - 1) + (j) << 1)
        S = 1, T = id(N - 1, M - 1) + 2, E = 0;
        for (int i = 1; i <= T; i ++) {
            elast[i] = 0;
            dis[i] = INF32;
        }
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j < M; j ++) {
                int t = read_int();
                int x = i == N ? S : id(i, j) + 1;
                int y = i == 1 ? T : id(i - 1, j);
                add_edge(x, y, t);
                add_edge(y, x, t);
            }
        }
        for (int i = 1; i < N; i ++) {
            for (int j = 1; j <= M; j ++) {
                int t = read_int();
                int x = j == 1 ? S : id(i, j - 1) + 1;
                int y = j == M ? T : id(i, j);
                add_edge(x, y, t);
                add_edge(y, x, t);
            }
        }
        for (int i = 1; i < N; i ++) {
            for (int j = 1; j < M; j ++) {
                int t = read_int();
                int x = id(i, j);
                int y = id(i, j) + 1;
                add_edge(x, y, t);
                add_edge(y, x, t);
            }
        }
        priority_queue<pair<int, int>> pq;
        pq.push(make_pair(0, S));
        dis[S] = 0;
        while (pq.size()) {
            int u = pq.top().second;
            int d = -pq.top().first;
            pq.pop();
            if (d != dis[u]) {
                continue;
            }
            if (u == T) {
                break;
            }
            for (int j = elast[u]; j; j = e[j].next) {
                int v = e[j].y;
                if (dis[v] > dis[u] + e[j].d) {
                    dis[v] = dis[u] + e[j].d;
                    pq.push(make_pair(-dis[v], v));
                }
            }
        }
        printf("%d\n", dis[T]);
    }
    return 0;
}