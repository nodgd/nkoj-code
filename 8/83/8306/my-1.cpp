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

const int MAX_N = 200000 + 5;

int N, M, K, ans;
int a[MAX_N], b[MAX_N];

int main() {
    N = read_int(), M = read_int(), K = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int() + a[i - 1];
        a[i] = a[i] > K ? K + 1 : a[i];
    }
    for (int i = 1; i <= M; i ++) {
        b[i] = read_int() + b[i - 1];
        b[i] = b[i] > K ? K + 1 : b[i];
    }
    for (int i = N, j = 0; i >= 0; i --) {
        for (; j < M && a[i] + b[j + 1] <= K; j ++);
        if (a[i] + b[j] <= K) {
            ans = max(ans, i + j);
        }
    }
    printf("%d\n", ans);
    return 0;
}