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

int N, a[MAX_N][2], used[MAX_N], du[MAX_N];
int lin[MAX_N], vis[MAX_N], vis_;

int hungary(int i) {
    for (int j = 0; j < 2; j ++) {
        int x = a[i][j];
        if (!used[x] && vis[x] != vis_) {
            vis[x] = vis_;
            if (!lin[x] || hungary(lin[x])) {
                lin[x] = i;
                return 1;
            }
        }
    }
    return 0;
}

bool check(int i0) {
    for (int i = 0; i < N; i ++) {
        lin[i] = 0;
    }
    for (int i = i0; i < N; i ++) {
        vis_ ++;
        if (!hungary(i)) {
            return false;
        }
    }
    return true;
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
        du[a[i][0]] ++;
        du[a[i][1]] ++;
        // printf("i=%d, a[i][0] = %d, a[i][1] = %d\n", i, a[i][0], a[i][1]);
    }
    if (!check(0)) {
        printf("No Answer\n");
        return 0;
    }
    for (int i = 0; i < N; i ++) {
        if (used[a[i][0]] || du[a[i][1]] == 1) {
            swap(a[i][0], a[i][1]);
        } else if (!used[a[i][1]]) {
            used[a[i][0]] = 1;
            if (!check(i + 1)) {
                used[a[i][0]] = 0;
                swap(a[i][0], a[i][1]);
            }
        }
        used[a[i][0]] = 1;
        du[a[i][0]] = 0;
        du[a[i][1]] --;
        // printf("i=%d, a[i][0]=%d, used=", i, a[i][0]);
        // for (int j = 0; j < N; j ++) {
        //     printf("%d", used[j]);
        // }
        // printf("\n");
    }
    for (int i = 0; i < N; i ++) {
        printf("%d%c", a[i][0], i + 1 < N ? ' ' : '\n');
    }
    return 0;
}