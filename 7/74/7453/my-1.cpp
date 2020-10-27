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

int N, Q;
int sa[3][MAX_N], rk[3][MAX_N];
int vis[MAX_N];

int main() {
    N = read_int();
    Q = read_int();
    for (int i = 0; i < 3; i ++) {
        for (int j = 1; j <= N; j ++) {
            sa[i][j] = read_int();
            rk[i][sa[i][j]] = j;
        }
    }
    for (int k = 1; k <= Q; k ++) {
        int op = read_int();
        if (op == 1) {
            int x = read_int();
            queue<int> q;
            q.push(x);
            vis[x] = k;
            while (!q.empty()) {
                x = q.front();
                q.pop();
                for (int i = 0; i < 3; i ++) {
                    for (int j = rk[i][x]; j <= N; j ++) {
                        int y = sa[i][j];
                        if (vis[y] != k) {
                            vis[y] = k;
                            q.push(y);
                        }
                    }
                }
            }
            x = 0;
            for (int j = 1; j <= N; j ++) {
                x += vis[j] == k;
            }
            printf(x == N ? "DA\n" : "NE\n");
        } else {
            int p = read_int() - 1;
            int x = read_int();
            int y = read_int();
            swap(rk[p][x], rk[p][y]);
            sa[p][rk[p][x]] = x;
            sa[p][rk[p][y]] = y;
        }
    }
    return 0;
}