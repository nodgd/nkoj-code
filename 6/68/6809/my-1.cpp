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

typedef long long i64;

const int MAX_N = 300000 + 5;
const int MAX_H = 1000000 + 5;

int N, K;
int H, h[MAX_N], cnt[MAX_H], ans[MAX_H];

int main() {
    N = read_int();
    K = read_int();
    for (int i = 1; i <= N; i ++) {
        h[i] = read_int();
        H = H < h[i] ? h[i] : H;
        cnt[h[i]] ++;
    }
    for (int i = K + 1; i <= H; i ++) {
        if (cnt[i]) {
            for (int j = K; j <= H; j += i) {
                ans[j] += cnt[i];
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", ans[h[i]] - !K, i < N ? ' ' : '\n');
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}