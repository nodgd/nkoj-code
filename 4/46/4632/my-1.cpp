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
typedef double f64;
inline f64 read_f64() {
    f64 x = 0;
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
    if (ch == '.') {
        f64 y = 0.1;
        for (ch = read_char(); ch >= '0' && ch <= '9'; ch = read_char(), y *= 0.1) {
            x += y * (ch - '0');
        }
    }
    return flag ? -x : x;
}

const int MAX_N = 500000 + 5;
const int MAX_SEG = 1 << 20 | 5;

f64 K;
int N, n, a[MAX_N], b[MAX_N];
int son[MAX_N], bro[MAX_N], siz[MAX_N];

void dfs(int i) {
    for (int j = son[i]; j; j = bro[j]) {
        dfs(j);
    }
    b[i] = a[n --];
}

int main() {
    N = read_int(), K = read_f64();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    sort(a + 1, a + 1 + N);
    for (int i = N, j; i >= 1; i --) {
        siz[i] ++;
        if (j = i / K) {
            bro[i] = son[j], son[j] = i;
            siz[j] += siz[i];
        }
    }
    n = N;
    for (int i = 1; i <= N; i ++) {
        if (!(int)(i / K)) {
            dfs(i);
        }
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", b[i], i < N ? ' ' : '\n');
    }
    return 0;
}