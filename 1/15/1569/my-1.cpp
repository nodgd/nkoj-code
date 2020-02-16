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

const int MAX_N = 200 + 5;
const int MAX_V = 20000 + 5;
const int MAX_E = 160000 + 5;

int n, M, N1, N2;
int m[MAX_N][MAX_N];
int E, ey[MAX_E], enext[MAX_E], elast[MAX_V];
int lin[MAX_V], vis[MAX_V], vis_, ans;

int hungary(int u) {
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (vis[v] != vis_) {
            vis[v] = vis_;
            if (!lin[v] || hungary(lin[v])) {
                lin[v] = u;
                return 1;
            }
        }
    }
    return 0;
}

int main() {
    n = read_int();
    M = read_int();
    while (M --) {
        int x = read_int();
        int y = read_int();
        m[x][y] = -1;
    }
    for (int i = 1; i <= n; i ++) {
        for (int j = 1; j <= n; j ++) {
            if (m[i][j] == 0) {
                m[i][j] = i + j & 1 ? ++ N1 : ++ N2;
            }
        }
    }
    for (int i = 1; i <= n; i ++) {
        for (int j = 1; j <= n; j ++) {
            static int dx[8] = {-2, -2, -1, -1, 1, 1, 2, 2};
            static int dy[8] = {-1, 1, -2, 2, -2, 2, -1, 1};
            if ((i + j & 1) && m[i][j] > 0) {
                for (int k = 0; k < 8; k ++) {
                    int x = i + dx[k];
                    int y = j + dy[k];
                    if (1 <= x && x <= n && 1 <= y && y <= n && m[x][y] > 0) {
                        ey[++ E] = m[x][y];
                        enext[E] = elast[m[i][j]];
                        elast[m[i][j]] = E;
                    }
                }
            }
        }
    }
    for (int i = 1; i <= N1; i ++) {
        vis_ ++;
        ans += hungary(i);
    }
    printf("%d\n", N1 + N2 - ans);
    return 0;
}