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

int N, M;
int p[MAX_N], c[MAX_N], cp[MAX_N], sp[MAX_N], f[MAX_N], mf[MAX_N];

int main() {
    N = read_int(), M = read_int();
    for (int i = 1; i <= N; i ++) {
        p[i] = sp[i] = i;
    }
    for (int i = 1, x, y; i <= M; i ++) {
        x = read_int(), y = read_int();
        p[x] = min(p[x], y), p[y] = min(p[y], x);
    }
    for (int i = N; i >= 1; i --) {
        sp[i] = i == N ? p[i] : min(p[i], sp[i + 1]);
        for (int j = p[i]; j <= N; j += j & -j) c[j] ++;
        for (int j = i - 1; j >= 1; j -= j & -j) cp[i] += c[j];
    }
    mf[1] = 1e9, mf[2] = f[2] = N - 1 - cp[2];
    for (int i = 3; i <= N; i ++) {
        f[i] = sp[i] == i ? f[i - 1] : mf[sp[i]] - cp[i];
        mf[i] = min(mf[i - 1], f[i]);
    }
    printf("%d\n", mf[N]);
    return 0;
}