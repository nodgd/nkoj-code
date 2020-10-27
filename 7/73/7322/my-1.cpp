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

const int MAX_N = 400 + 5;
const int MAX_M = 50000 + 5;

int N, M, ans;
int u[MAX_M], v[MAX_M], f[MAX_N];
bitset<MAX_N> s[MAX_N];

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        u[i] = read_int();
        v[i] = read_int();
    }
    for (int k = 1; k <= N; k ++) {
        f[k] = 1;
        s[k][k] = 1;
        for (int i = M; i >= 1; i --) {
            if (s[k][u[i]]) {
                if (s[k][v[i]]) {
                    f[k] = 0;
                    break;
                } else {
                    s[k][v[i]] = 1;
                }
            } else {
                if (s[k][v[i]]) {
                    s[k][u[i]] = 1;
                }
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        if (f[i]) {
            for (int j = i + 1; j <= N; j ++) {
                if (f[j] && (s[i] & s[j]).none()) {
                    ans ++;
                }
            }
        }
    }
    printf("%d\n", ans);
    return 0;
}