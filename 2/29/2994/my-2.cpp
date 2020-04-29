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

const int MAX_K = 5000 * 5000 + 5;

int N, M, K, t[MAX_K], p[MAX_K];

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

void solve() {
    for (register int i = 0; i < K; i ++) {
        p[t[i]] = i + 1;
    }
    for (int k = 0; k < K; k ++) {
        if (p[k]) {
            printf("%d ", k + 1);
            const int pk = p[k] - 1;
            register const int py = pk % M;
            for (register int i = pk + M; i < K && p[t[i - 1]]; i += M) {
                for (register int j = i - 1; j >= i - py && p[t[j]]; j --) {
                    p[t[j]] = 0;
                }
            }
            for (register int i = pk - M; i >= 0 && p[t[i + 1]]; i -= M) {
                for (register int j = i + 1; j < i - py + M && p[t[j]]; j ++) {
                    p[t[j]] = 0;
                }
            }
        }
    }
    printf("\n");
}

int main() {
    init();
    fprintf(stderr, "clock=%d\n", clock());
    solve();
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}