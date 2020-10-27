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

int N, M;
int elast[MAX_N];
struct Edge {
    int y, next;
} e[MAX_N << 1];
int dfn[MAX_N][2], dfn_;
vector<int> pos[MAX_N];

void dfs(int u, int fa, int dep) {
    dfn[u][0] = ++ dfn_;
    pos[dep].push_back(dfn_);
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fa) {
            dfs(v, u, dep + 1);
        }
    }
    dfn[u][1] = dfn_;
}

int main() {
    N = read_int();
    M = read_int();
    int rt = N;
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int();
        int y = read_int();
        rt = rt + i - y;
        e[j].y = y;
        e[j].next = elast[x];
        elast[x] = j ++;
    }
    dfs(rt, 0, 1);
    while (M --) {
        int i = read_int();
        int k = read_int();
        int r = upper_bound(pos[k].begin(), pos[k].end(), dfn[i][1]) -
                lower_bound(pos[k].begin(), pos[k].end(), dfn[i][0]);
        printf("%d\n", r);
    }
    return 0;
}