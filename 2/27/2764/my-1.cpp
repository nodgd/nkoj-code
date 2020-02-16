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

const int MAX_N = 500 + 5;

int N, a[MAX_N], A;
int b0[MAX_N], b[MAX_N], tb[MAX_N];
int vis[MAX_N], ans;

bool check_remove(int I) {
    if ((A - a[I] & 1) || a[I] > N - 1 || a[I] < 0) {
        return false;
    }
    if (vis[a[I]]) {
        return vis[a[I]] == 2;
    }
    for (int i = 1, k = 0; i <= N; i ++) {
        k |= b0[i] == a[I];
        b[i] = b0[i + k];
    }
    // printf("I = %d\n", I);
    // for (int i = 1; i <= N; i ++) {
    //     printf("%d,", b[i]);
    // }
    // printf("\n");
    for (int i = 1; i <= N; i ++) {
        if (b[i]) {
            int x = b[i];
            b[i] = 0;
            if (b[N - x + 1] < 1) {
                return false;
            }
            for (int j = 0; j < x; j ++) {
                b[N - j] --;
            }
            for (int j0 = i + 1, j1 = N - x + 1, k = i + 1; k <= N; ) {
                if (j0 <= N - x && (j1 > N || b[j0] <= b[j1])) {
                    tb[k ++] = b[j0 ++];
                } else {
                    tb[k ++] = b[j1 ++];
                }
            }
            for (int j = i + 1; j <= N; j ++) {
                b[j] = tb[j];
            }
        }
    }
    return true;
}

int main() {
    N = read_int();
    for (int i = 1; i <= N + 1; i ++) {
        a[i] = read_int();
        A += a[i];
        b0[i] = a[i];
    }
    sort(b0 + 1, b0 + 1 + N + 1);
    for (int i = 1; i <= N + 1; i ++) {
        if (check_remove(i)) {
            vis[a[i]] = 2;
            ans ++;
        } else {
            vis[a[i]] = 1;
        }
    }
    printf("%d\n", ans);
    for (int i = 1; i <= N + 1; i ++) {
        if (vis[a[i]] == 2) {
            printf("%d\n", i);
        }
    }
    return 0;
}