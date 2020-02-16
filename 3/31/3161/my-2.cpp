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

const int MAX_N = 1000 + 5;
const int MAX_M = 500000 + 5;

int N, M, A;
int a[MAX_N];
int b[MAX_M], c[MAX_M];

void erase(int x) {
    int l = 1, r = M;
    while (l < r) {
        int mid = l + r >> 1;
        if (b[mid] < x) {
            l = mid + 1;
        } else {
            r = mid;
        }
    }
    c[l] --;
}

int main() {
    N = read_int();
    M = N * (N - 1) >> 1;
    for (int i = 1; i <= M; i ++) {
        b[i] = read_int();
    }
    sort(b + 1, b + 1 + M);
    int m = 1;
    c[1] = 1;
    for (int i = 2; i <= M; i ++) {
        if (b[i] != b[m]) {
            b[++ m] = b[i];
            c[m] = 1;
        } else {
            c[m] ++;
        }
    }
    M = m;
    A = b[M];
    a[1] = 0;
    a[2] = A;
    erase(a[2] - a[1]);
    for (int i = 3; i < N; i += 2) {
        for (; c[M] == 0; M --);
        a[i] = b[M];
        a[i + 1] = A - a[i];
        erase(abs(a[i] - a[i + 1]));
        for (int j = 1; j < i; j ++) {
            erase(abs(a[j] - a[i]));
            erase(abs(a[j] - a[i + 1]));
        }
    }
    if (N & 1) {
        a[N] = A >> 1;
    }
    sort(a + 1, a + 1 + N);
    for (int i = 1; i <= N; i ++) {
        printf("%d\n", a[i]);
    }
    return 0;
}