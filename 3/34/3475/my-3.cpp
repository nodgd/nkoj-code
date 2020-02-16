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
const int MAX_N2 = 1000000 + 5;

int N, a[MAX_N];
int M, val[MAX_N2], cnt[MAX_N2];

int gcd(int a, int b) {
    while (b) {
        int t = a % b;
        a = b;
        b = t;
    }
    return a;
}

int main() {
    N = read_int();
    for (int i = 1; i <= N * N; i ++) {
        val[i] = read_int();
    }
    sort(val + 1, val + 1 + N * N);
    for (int i = 1; i <= N * N; i ++) {
        if (val[M] != val[i]) {
            val[++ M] = val[i];
        }
        cnt[M] ++;
    }
    for (int i = N; i >= 1; i --) {
        for (; !cnt[M]; M --);
        a[i] = val[M];
        cnt[M] --;
        for (int j = i + 1; j <= N; j ++) {
            cnt[lower_bound(val + 1, val + 1 + M, gcd(a[i], a[j])) - val] -= 2;
        }
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", a[i], i < N ? ' ' : '\n');
    }
    return 0;
}