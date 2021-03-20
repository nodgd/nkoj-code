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

const int MAX_N = 50000 + 5;
const int MAX_M = 200 + 5;
const int MAX_Q = 200000 + 5;
const int P = 1000000007;

int Q, q[MAX_Q][3], N, M;
int s[MAX_N][MAX_M], c[MAX_M][MAX_M];

int main() {
    Q = read_int();
    for (int i = 1; i <= Q; i ++) {
        q[i][0] = read_int();
        q[i][1] = read_int();
        q[i][2] = read_int();
        N = max(N, q[i][0] - 1);
        M = max(M, q[i][1] + q[i][2] - 2);
    }
    s[0][0] = 1;
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= i && j <= M; j ++) {
            s[i][j] = (s[i - 1][j - 1] + (i - 1ll) * s[i - 1][j]) % P;
        }
    }
    for (int i = 0; i <= M; i ++) {
        c[i][0] = 1;
        for (int j = 1; j <= i; j ++) {
            c[i][j] = c[i - 1][j - 1] + c[i - 1][j];
            c[i][j] -= c[i][j] >= P ? P : 0;
        }
    }
    for (int i = 1; i <= Q; i ++) {
        int n = q[i][0], a = q[i][1], b = q[i][2];
        if (a < 1 || b < 1 || a + b - 1 > n) {
            printf("0\n");
        } else {
            n = 1ll * s[n - 1][a + b - 2] * c[a + b - 2][a - 1] % P;
            printf("%d\n", n);
        }
    }
    return 0;
}