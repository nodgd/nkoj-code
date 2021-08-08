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

const int MAX_N = 500000 + 5;

int N;
int a[MAX_N];
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
int fath[MAX_N], fi[MAX_N], fo[MAX_N];

void dp1(int u, int fa) {
    fath[u] = fa;
    int t1 = 0, t2 = 0;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dp1(v, u);
            if (t1 < fi[v]) t2 = t1, t1 = fi[v];
            else if (t2 < fi[v]) t2 = fi[v];
        }
    }
    fi[u] = max(t2, a[u]);
}
void dp2(int u, int fa) {
    int t1 = fo[u], t2 = 0, t3 = 0, v1 = fa, v2;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            if (t1 < fi[v]) t3 = t2, t2 = t1, t1 = fi[v], v2 = v1, v1 = v;
            else if (t2 < fi[v]) t3 = t2, t2 = fi[v], v2 = v;
            else if (t3 < fi[v]) t3 = fi[v];
        }
    }
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            fo[v] = v == v1 || v == v2 ? max(t3, a[u]) : max(t2, a[u]);
            dp2(v, u);
        }
    }
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int(), y = read_int();
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    dp1(1, 0);
    dp2(1, 0);
    for (int i = 1; i <= N; i ++) {
        int ans = max(a[i], fo[i]);
        for (int j = elast[i], v; j; j = enext[j]) {
            if ((v = ey[j]) != fath[i]) {
                ans = max(ans, fi[v]);
            }
        }
        printf("%d%c", ans, i < N ? ' ' : '\n');
    }
    return 0;
}