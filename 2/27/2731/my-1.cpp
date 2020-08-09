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

int N, M, Q;
int elast[MAX_N];
struct Edge {
    int y, next;
} e[MAX_N << 1];
int dfn[MAX_N], dfn_, low[MAX_N];
stack<int> s;
int son[MAX_N], bro[MAX_N];

void dfs_tarjan(int u) {
    dfn[u] = low[u] = ++ dfn_;
    s.push(u);
     
}



int main() {
    N = read_int();
    M = read_int();
    Q = read_int();
    for (int i = 1, j = 1; i <= M; i ++) {
        int x = read_int();
        int y = read_int();
        e[j].y = y;
        e[j].next = elast[x];
        elast[x] = j ++;
        e[j].y = x;
        e[j].next = elast[y];
        elast[y] = j ++;
    }
    dfs_tarjan(1);

}