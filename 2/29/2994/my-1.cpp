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

int t[MAX_K], p[MAX_K];

int main() {
    int x = read_int();
    int a = read_int();
    int b = read_int();
    int c = read_int();
    int d = read_int();
    int N = read_int();
    int M = read_int();
    int Q = read_int();
    int K = N * M;
    for (int i = 1; i <= K; i ++) {
        x = ((1ll * a * x + b) * x + c) % d;
        int j = x % i + 1;
        t[i] = t[j];
        t[j] = i;
    }
    for (int i = 1; i <= Q; i ++) {
        int u = read_int();
        int v = read_int();
        swap(t[u], t[v]);
    }
    fprintf(stderr, "clock=%d\n", clock());
    for (int i = 1; i <= K; i ++) {
        p[t[i]] = i;
    }
    for (int k = 1; k <= K; k ++) {
        if (p[k]) {
            printf("%d ", k);
            int px = (p[k] - 1) / M + 1;
            int py = (p[k] - 1) % M + 1;
            for (int i = px + 1; i <= N && p[t[(i - 1) * M + py - 1]]; i ++) {
                for (int j = py - 1; j >= 1 && p[t[(i - 1) * M + j]]; j --) {
                    p[t[(i - 1) * M + j]] = 0;
                }
            }
            for (int i = px - 1; i >= 1 && p[t[(i - 1) * M + py + 1]]; i --) {
                for (int j = py + 1; j <= M && p[t[(i - 1) * M + j]]; j ++) {
                    p[t[(i - 1) * M + j]] = 0;
                }
            }
        }
    }
    printf("\n");
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}