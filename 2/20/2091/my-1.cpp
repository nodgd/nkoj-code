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

const int MAX_N = 50 + 5;

int N;
char who[MAX_N], out[MAX_N], fri[MAX_N][MAX_N];
char e[MAX_N][MAX_N];
int lin[MAX_N], vis[MAX_N], vis_, ans;

int hungary(int u) {
    for (int v = 1; v <= N; v ++) {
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
    int T = read_int();
    while (T --) {
        N = read_int();
        for (int i = 1; i <= N; i ++) {
            who[i] = read_int();
        }
        for (int i = 1; i <= N; i ++) {
            out[i] = read_int();
            out[i] &= who[i];
        }
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= N; j ++) {
                fri[i][j] = read_int();
            }
        }
        for (int i = 1; i <= N; i ++) {
            if (!out[i]) {
                for (int j = 1; j <= N; j ++) {
                    e[i][j] = who[j] && fri[i][j];
                }
                e[i][i] = who[i];
            }
        }
        ans = 1;
        for (int i = 1; i <= N; i ++) {
            vis_ ++;
            if (!out[i] && !hungary(i)) {
                ans = 0;
                break;
            }
        }
        printf(ans ? "^.^\n" : "T.T\n");
        for (int i = 1; i <= N; i ++) {
            lin[i] = 0;
        }
    }
    return 0;
}