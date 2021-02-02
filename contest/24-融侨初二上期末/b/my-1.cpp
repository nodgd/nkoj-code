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

int N, M, X, Y;
bool v[MAX_N][2], f[MAX_N][2];

int main() {
    N = read_int();
    M = read_int();
    X = read_int();
    Y = read_int();
    if (X > Y) swap(X, Y);
    if (X == Y) {
        for (int i = 1; i <= N; i ++) v[i][0] = 1;
    } else if ((X & 1) == (Y & 1)) {
        for (int i = X; i <= Y; i += 2) v[i][0] = 1;
        for (int i = 1; i <= N; i ++) v[i][1] = !v[i][0];
        v[X][1] = v[Y][1] = 1;
    } else {
        for (int i = 1; i <= X; i ++) v[i][0] = 1;
        for (int i = Y; i >= X; i -= 2) v[i][0] = 1;
        for (int i = 1; i <= N; i ++) v[i][1] = !v[i][0];
        v[X][1] = v[Y][1] = 1;
    }
    for (int i = 1; i <= N; i ++) {
        for (int k = read_int(); k --; ) {
            int x = read_int();
            f[x][0] |= v[i][0];
            f[x][1] |= v[i][1];
        }
    }
    int ans0 = 0, ans1 = 0;
    for (int i = 1; i <= M; i ++) {
        ans0 += f[i][0];
        ans1 += f[i][1];
    }
    printf("%d\n", max(ans0, ans1));
    return 0;
}