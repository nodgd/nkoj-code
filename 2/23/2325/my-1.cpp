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

const int MAX_N = 100 + 5;
const int MAX_V = 10000 + 5;
const int MAX_E = 50000 + 5;
const int INF32 = 999999999;

int N, M;
int ar[MAX_N][MAX_N], ad[MAX_N][MAX_N];//输入的矩阵

int S, T, E;   //最短路的起点和终点、边
int elast[MAX_V], dis[MAX_V];   //最短路需要的数组
struct Edge {   //边数组不一定要从2开始，因为不需要正反边的对应关系
    int y, d, next;
} e[MAX_E];

inline void add_edge(int a, int b, int d) {
    e[++ E].y = b;
    e[E].d = d;
    e[E].next = elast[a];
    elast[a] = E;
}

void solve() {
    /*
    中间的区域有(n-1)*(m-1)个，编号从1 ~ (n-1)*(m-1)
    计算规则：
    (i,j)   -------------   (i,j+1)
      |                        |
      |    [(i-1)*(m-1)+j]     |
      |                        |
    (i+1,j) -------------   (i+1,j+1)
    */
    #define id(i,j) (((i)-1)*(M-1)+(j))
    S = (N - 1) * (M - 1) + 1;
    T = S + 1;
    E = 0;
    for (int i = 1; i <= T; i ++) {
        elast[i] = 0;
    }

    //网络流图横向，最短路图竖向的边
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j < M; j ++) {
            //交叉点(i,j)  ↗和↘两个格子
            int x = i == 1 ? T : id(i - 1, j);
            int y = i == N ? S : id(i, j);
            add_edge(y, x, ar[i][j]);           //正向边
            if (x != T || y != S) {
                add_edge(x, y, 0);              //反向边
            }
        }
    }
    //网络流图竖向，最短路图横向的边
    for (int i = 1; i < N; i ++) {
        for (int j = 1; j <= M; j ++) {
            //交叉点(i,j)  ↙和↘两个格子
            int x = j == 1 ? S : id(i, j - 1);
            int y = j == M ? T : id(i, j);
            add_edge(x, y, ad[i][j]);           //正向边
            if (x != S || y != T) {
                add_edge(y, x, 0);              //反向边
            }
        }
    }

    //跑最短路
    for (int i = 1; i <= T; i ++) {
        dis[i] = INF32;
    }
    priority_queue<pair<int, int>> pq;  //堆的节点是(-dis[i], i)
    dis[S] = 0;
    pq.push(make_pair(0, S));
    while (pq.size()) {
        int u = pq.top().second;
        int d = -pq.top().first;
        pq.pop();
        if (dis[u] != d) {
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

int main() {
    while (!read_eof()) {
        N = read_int();
        M = read_int();
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j < M; j ++) {
                ar[i][j] = read_int();
            }
        }
        for (int i = 1; i < N; i ++) {
            for (int j = 1; j <= M; j ++) {
                ad[i][j] = read_int();
            }
        }
        solve();
    }
    return 0;
}