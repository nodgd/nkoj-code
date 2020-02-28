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

const int MAX_N = 500 + 5;

int N1, N2, M;
char e[MAX_N][MAX_N];
int lin[MAX_N], vis[MAX_N], vis_;

int hungary(int u) {
    for (int v = 1; v <= N2; v ++) {
        if (e[u][v] && vis[v] != vis_) {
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
    N1 = read_int();
    N2 = read_int();
    M = read_int();
    while (M --) {
        int a = read_int();
        int b = read_int();
        e[a][b - N1] = 1;
    }
    int ans = N1 + N2;
    for (int i = 1; i <= N1; i ++) {
        vis_ ++;
        ans -= hungary(i);
    }
    printf("%d\n", ans);
    for (int i = 1; i <= N2; i ++) {
        lin[i] = 0;
    }
    int ans1 = N1 + N2 - 1;
    for (int i = 1; i <= N1; i ++) {
        if (i == 2) {
            continue;
        }
        vis_ ++;
        ans1 -= hungary(i);
    }
    for (int i = 1; i <= N2; i ++) {
        lin[i] = 0;
    }
    int ans2 = N1 + N2 - 1;
    for (int i = 2; i <= N1; i ++) {
        vis_ ++;
        ans2 -= hungary(i);
    }
    ans = max(ans1, ans2);
    printf("%d\n", ans);
    return 0;
}