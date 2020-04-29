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

const int MAX_N = 40000 + 5;

int N, M, n, Root;
int id[MAX_N], dfi[MAX_N][2], dfi_;
int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];

void dfs(int u, int fa) {
    dfi[u][0] = ++ dfi_;
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fa) {
            dfs(v, u);
        }
    }
    dfi[u][1] = dfi_;
}

int main() {
    N = read_int();
    for (int i = 1, j = 1; i <= N; i ++) {
        int x = read_int();
        int y = read_int();
        if (y == -1) {
            id[x] = id[x] ? id[x] : ++ n;
            Root = id[x];
        } else {
            id[x] = id[x] ? id[x] : ++ n;
            id[y] = id[y] ? id[y] : ++ n;
            x = id[x];
            y = id[y];
            ey[j] = y;
            enext[j] = elast[x];
            elast[x] = j ++;
            ey[j] = x;
            enext[j] = elast[y];
            elast[y] = j ++;
        }
    }
    dfs(Root, 0);
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        int x = read_int();
        int y = read_int();
        if (!id[x] || !id[y]) {
            printf("0\n");
        } else {
            x = id[x];
            y = id[y];
            if (dfi[x][0] <= dfi[y][0] && dfi[y][0] <= dfi[x][1]) {
                printf("1\n");
            } else if (dfi[y][0] <= dfi[x][0] && dfi[x][0] <= dfi[y][1]) {
                printf("2\n");
            } else {
                printf("0\n");
            }
        }
    }
    return 0;
}