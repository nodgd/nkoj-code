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

const int MAX_N = 5000 + 5;
const int MAX_K = 5000 * 5000 + 5;

int N, M, K, t[MAX_K];
int p[MAX_K], f[MAX_N], g[MAX_N];

void init() {
    register int x = read_int();
    register const long long a = read_int();
    register const int b = read_int();
    register const int c = read_int();
    register const int d = read_int();
    N = read_int();
    M = read_int();
    K = N * M;
    for (register int i = 0; i < K; i ++) {
        x = ((a * x + b) * x + c) % d;
        register const int j = x % (i + 1);
        t[i] = t[j];
        t[j] = i;
    }
    int Q = read_int();
    for (int i = 1; i <= Q; i ++) {
        int u = read_int() - 1;
        int v = read_int() - 1;
        swap(t[u], t[v]);
    }
}

int main() {
    init();
    for (int i = 0, k = 0; i < N; i ++) {
        for (int j = 0; j < M; j ++, k ++) {
            p[t[i * M + j]] = i << 16 | j;
        }
    }
    for (int i = 0; i < N; i ++) {
        f[i] = 0, g[i] = M - 1;
    }
    for (int v = 0; v < N * M; v ++) {
        int x = p[v] >> 16, y = p[v] & 0xffff;
        if (f[x] <= y && y <= g[x]) {
            printf("%d ", v + 1);
            for (int i = x - 1; i >= 0 && g[i] > y; i --) {
                g[i] = y;
            }
            for (int i = x + 1; i < N && f[i] < y; i ++) {
                f[i] = y;
            }
        }
    }
    return 0;
}