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
int lin_[MAX_N];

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
    int res = 0, ans1, ans2;
    for (int i = 3; i <= N1; i ++) {
        vis_ ++;
        res += hungary(i);
    }
    memcpy(lin_, lin, sizeof(int) * (N2 + 1));
    vis_ ++;
    res += hungary(2);
    ans2 = N1 + N2 - 1 - res;
    vis_ ++;
    res += hungary(1);
    ans1 = N1 + N2 - res;
    memcpy(lin, lin_, sizeof(int) * (N2 + 1));
    vis_ ++;
    res = N1 + N2 - 1 - ans2;
    res += hungary(1);
    ans2 = max(ans2, N1 + N2 - 1 - res);
    printf("%d\n", ans1);
    printf("%d\n", ans2);
    return 0;
}