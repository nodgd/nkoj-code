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
const int MAX_M = 300000 + 5;

int N, M, e;
int ex[MAX_M], ey[MAX_M], enext[MAX_M], elast[MAX_N];
int vis[MAX_N], qc;

bool check() {
    static int q[MAX_N], qhead, qtail;
    q[0] = ex[e];
    qhead = 0;
    qtail = 1;
    vis[ex[e]] = e;
    while (qhead != qtail) {
        int u = q[qhead ++];
        for (int j = elast[u]; j; j = enext[j]) {
            int v = ey[j];
            if (j != e && vis[v] != e) {
                if (v == ey[e]) {
                    return true;
                }
                vis[v] = e;
                q[qtail ++] = v;
            }
        }
    }
    qc += qhead;
    return false;
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        ex[i] = read_int();
        ey[i] = read_int();
        enext[i] = elast[ex[i]];
        elast[ex[i]] = i;
    }
    for (e = 1; e <= M; e ++) {
        if (e % 1000 == 0) {
            fprintf(stderr, "clock=%d e=%d\n", clock(), e);
        }
        printf(check() ? "Yes\n" : "No\n");
    }
    fprintf(stderr, "clock=%d, qc=%d\n", clock(), qc);
    return 0;
}