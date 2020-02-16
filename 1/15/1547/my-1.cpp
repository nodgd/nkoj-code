#include <stdio.h>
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

const int MAX_N = 1080 + 5;

int N, x[MAX_N], y[MAX_N], r[MAX_N], vis[MAX_N];

int main() {
    N = read_int();
    int k;
    for (int i = 1; i <= N;  i++) {
        x[i] = read_int();
        y[i] = read_int();
        r[i] = read_int();
        if (x[i] == 0 && y[i] == 0) {
            k = i;
        }
    }
    vis[k] = true;
    for (int i = 2; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            if (!vis[j] && 
                (x[j] - x[k]) * (x[j] - x[k]) + 
                (y[j] - y[k]) * (y[j] - y[k]) == 
                (r[j] + r[k]) * (r[j] + r[k])) {
                k = j;
                break;
            }
        }
        vis[k] = true;
    }
    printf("%d %d\n", x[k], y[k]);
    return 0;
}