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

int N;
int a[MAX_N], c[MAX_N], ans[MAX_N];
int elast[MAX_N];
struct Edge {
    int y, next;
} e[MAX_N << 1];

void dfs(int u, int fa) {
    for (int j = a[u]; j >= 1; j -= j & -j) {
        ans[a[u]] += c[j];
    }
    for (int j = a[u]; j <= N; j += j & -j) {
        c[j] ++;
    }
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fa) {
            dfs(v, u);
        }
    }
    for (int j = a[u]; j <= N; j += j & -j) {
        c[j] --;
    }
}

int main() {
    N = read_int();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int();
        int y = read_int();
        e[j].y = y;
        e[j].next = elast[x];
        elast[x] = j ++;
        e[j].y = x;
        e[j].next = elast[y];
        elast[y] = j ++;
    }
    for (int i = 1; i <= N; i ++) {
        int p = read_int();
        a[p] = i;
    }
    dfs(1, 0);
    for (int i = 1; i <= N; i ++) {
        printf("%d\n", ans[i]);
    }
    return 0;
}