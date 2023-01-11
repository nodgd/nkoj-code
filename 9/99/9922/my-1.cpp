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
const int MAX_V = 2200000 + 5;

int N, L, Q;
int n[MAX_N], sn[MAX_N];
vector<int> p[MAX_N];
int E, elast[MAX_V];
struct Edge {
    int y, z, next;
} e[MAX_V << 1];
int dis[MAX_V], q[MAX_V << 1], qh, qt;

void add_edge(int x, int y, int z) {
    // printf("x=%d,y=%d,z=%d\n", x, y, z);
    E ++, e[E].y = y, e[E].z = z, e[E].next = elast[x], elast[x] = E;
}

int main () {
    N = read_int(), L = read_int(), Q = read_int();
    for (int i = 1; i <= N; i ++) {
        n[i] = read_int();
        sn[i] = sn[i - 1] + n[i] + 1;
        p[i].resize(n[i] + 2);
        for (int j = 1; j <= n[i]; j ++) {
            p[i][j] = read_int();
        }
        p[i].back() = L;
    }
    for (int i = 1; i < N; i ++) {
        for (int j = 1, k = 1; j <= n[i]; j ++) {
            for (; p[i + 1][k] < p[i][j]; k ++);
            add_edge(sn[i - 1] + j + 1, sn[i] + k, 1);
            add_edge(sn[i] + k, sn[i - 1] + j, 0);
        }
    }
    for (int i = N, j = 1; j <= n[i]; j ++) {
        add_edge(sn[i - 1] + j + 1, sn[i - 1] + j, 1);
    }
    for (int i = 1; i <= sn[N]; i ++) {
        dis[i] = 1e9;
    }
    qh = qt = MAX_V;
    for (int i = 1; i <= N; i ++) {
        q[qt ++] = sn[i];
        dis[sn[i]] = 0;
    }
    while (qh != qt) {
        for (int u = q[qh ++], j = elast[u], v; j; j = e[j].next) {
            if (dis[v = e[j].y] > dis[u] + e[j].z) {
                dis[v] = dis[u] + e[j].z;
                (e[j].z ? q[qt ++] : q[-- qh]) = v;
            }
        }
    }
    for (int i = 1; i <= Q; i ++) {
        int j = read_int();
        printf("%d\n", dis[sn[j -1] + 1]);
    }
    return 0;
}