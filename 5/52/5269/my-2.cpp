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

const int MAX_N = 10000 + 5;

int N, a[MAX_N][2];
int lin[MAX_N], vis[MAX_N], vis_;

int hungary(int i) {
    for (int j = 0; j <= 1; j ++) {
        int x = a[i][j];
        if (vis[x] != vis_) {
            vis[x] = vis_;
            if (!lin[x] || hungary(lin[x])) {
                lin[x] = i;
                return 1;
            }
        }
    }
    return 0;
}

int main() {
    N = read_int();
    for (int i = 0; i < N; i ++) {
        int d = read_int();
        a[i][0] = (i + d) % N;
        a[i][1] = (i - d + N) % N;
        if (a[i][0] > a[i][1]) {
            swap(a[i][0], a[i][1]);
        }
        //a[i][0]  <  a[i][1]
    }
    for (int i = N - 1; i >= 0; i --) {
        vis_ ++;
        if (!hungary(i)) {
            printf("No Answer\n");
            return 0;
        }
    }
    for (int i = 0; i < N; i ++) {
        a[lin[i]][0] = i;
    }
    for (int i = 0; i < N; i ++) {
        printf("%d%c", a[i][0], i + 1 < N ? ' ' : '\n');
    }
    return 0;
}