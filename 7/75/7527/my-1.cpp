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

const int MAX_N = 1000000 + 5;

int N, M, ans;
int elast[MAX_N];
struct Edge {
    int y, next;
} e[MAX_N << 1];
int dfn[MAX_N], dfn_, low[MAX_N];
stack<int> st_e, st_v;

void dfs_tarjan(int u, int fa) {
    low[u] = dfn[u] = ++ dfn_;
    st_v.push(u);
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (!dfn[v]) {
            st_e.push(j);
            dfs_tarjan(v, u);
            low[u] = min(low[u], low[v]);
            if (low[v] >= dfn[u]) {
                int cnt_e = 0, cnt_v = 1, res = 0;
                for (int i = 0; !st_e.empty() && i != j;) {
                    i = st_e.top(), st_e.pop();
                    cnt_e ++, res ^= i >> 1;
                }
                for (int i = 0; !st_v.empty() && i != v; ) {
                    i = st_v.top(), st_v.pop();
                    cnt_v ++;
                }
                ans ^= cnt_v == cnt_e ? res : 0;
            }
        } else if (v != fa && dfn[v] < dfn[u]) {
            st_e.push(j);
            low[u] = min(low[u], dfn[v]);
        }
    }
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1, j = 2; i <= M; i ++) {
        int x = read_int();
        int y = read_int();
        e[j].y = y;
        e[j].next = elast[x];
        elast[x] = j ++;
        e[j].y = x;
        e[j].next = elast[y];
        elast[y] = j ++;
    }
    dfs_tarjan(1, 0);
    printf("%d\n", ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}