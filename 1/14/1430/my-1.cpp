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

const int MAX_N = 200 + 5;
const int MAX_M = 20000 + 5;

int N, M, A, m;
int a[MAX_N], b0[MAX_M];
int b[MAX_M], c[MAX_M];

bool erase(int x) {
    int l = 1, r = m;
    while (l < r) {
        int mid = l + r >> 1;
        if (b[mid] < x) {
            l = mid + 1;
        } else {
            r = mid;
        }
    }
    if (b[l] != x || c[l] <= 0) {
        return false;
    }
    c[l] --;
    return true;
}

bool solve_try(int a12, int a13, int a23) {
    if (a12 + a13 - a23 & 1) {
        return false;
    }
    a[1] = a12 + a13 - a23 >> 1;
    a[2] = a12 - a[1];
    a[3] = a13 - a[1];
    if (a[1] < 0 || a[2] < 0 || a[3] < 0) {
        return false;
    }
    m = 1;
    b[1] = b0[1];
    c[1] = 1;
    for (int i = 2; i <= M; i ++) {
        if (b[m] != b0[i]) {
            b[++ m] = b0[i];
            c[m] = 1;
        } else {
            c[m] ++;
        }
    }
    if (!erase(a[1] + a[2]) || 
        !erase(a[1] + a[3]) ||
        !erase(a[2] + a[3])) {
        return false;
    }
    for (int i = 4, k = 1; i <= N; i ++) {
        for (; c[k] == 0; k ++);
        a[i] = b[k] - a[1];
        if (a[i - 1] > a[i]) {
            return false;
        }
        for (int j = 1; j < i; j ++) {
            if (!erase(a[j] + a[i])) {
                return false;
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", a[i], i < N ? ' ' : '\n');
    }
    return true;
}

int main() {
    N = read_int();
    M = N * (N - 1) >> 1;
    for (int i = 1; i <= M; i ++) {
        b0[i] = read_int();
    }
    sort(b0 + 1, b0 + 1 + M);
    for (int i = 3; i <= N; i ++) {
        if (solve_try(b0[1], b0[2], b0[i])) {
            return 0;
        }
    }
    printf("Impossible\n");
    return 0;
}