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

const int MAX_V = 10000 + 5;
const int MAX_N = 1000000 + 5;

int N;
int lin[MAX_N], vis[MAX_N], vis_;
int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_V];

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
    N = read_int();
    for (int i = 1, j = 1; i <= N; i ++) {
        int a = read_int();
        int b = read_int();
        ey[j] = i;
        enext[j] = elast[a];
        elast[a] = j ++;
        ey[j] = i;
        enext[j] = elast[b];
        elast[b] = j ++;
    }
    for (int i = 1; ; i ++) {
        vis_ ++;
        if (!hungary(i)) {
            printf("%d\n", i - 1);
            break;
        }
    }
    return 0;
}
