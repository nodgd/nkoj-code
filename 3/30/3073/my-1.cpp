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

const int MAX_N = 15 + 5;
const int MAX_2N = 1 << 15 | 5;
const int INF32 = 1e9;

int N, M, Q;
int e[MAX_N][MAX_N];
int f[MAX_2N][MAX_N], vis[MAX_N];

int main() {
    N = read_int(), M = read_int(), Q = read_int();
    for (int i = 0; i < N; i ++) {
        for (int j = 0; j < N; j ++) {
            e[i][j] = INF32;
        }
        e[i][i] = 0;
    }
    for (int i = 1; i <= M; i ++) {
        int x = read_int() - 1, y = read_int() - 1, z = read_int();
        e[x][y] = min(e[x][y], z);
        e[y][x] = min(e[y][x], z);
    }
    for (int s = 1; s < 1 << N; s ++) {
        for (int i = 0; i < N; i ++) {
            if (s == 1 << i) {
                f[s][i] = 0;
            } else {
                f[s][i] = INF32;
                for (int t = s - 1 & s; t > s >> 1; t = t - 1 & s) {
                    f[s][i] = min(f[s][i], f[t][i] + f[s - t][i]);
                }
            }
        }
        for (int i = 0; i < N; i ++) {
            int k = -1, t = INF32;
            for (int j = 0; j < N; j ++) {
                if (vis[j] != s && t > f[s][j]) {
                    t = f[s][j], k = j;
                }
            }
            vis[k] = s;
            for (int j = 0; j < N; j ++) {
                f[s][j] = min(f[s][j],  f[s][k] + e[k][j]);
            }
        }
    }
    for (int i = 1; i <= Q; i ++) {
        int s = 0, res = INF32;
        for (int k = read_int(); k --; ) {
            s |= 1 << read_int() - 1;
        }
        for (int j = 0; j < N; j ++) {
            res = min(res, f[s][j]);
        }
        printf("%d\n", res);
    }
    return 0;
}