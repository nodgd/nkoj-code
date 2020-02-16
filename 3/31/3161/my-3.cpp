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

int main() {
    N = read_int();
    int m = N * (N - 1) >> 1;
    for (int i = 1; i <= m; i ++) {
        val[i] = read_int();
    }
    sort(val + 1, val + 1 + m);
    val[0] = -1;
    for (int i = 1; i <= m; i ++) {
        if (val[M] != val[i]) {
            val[++ M] = val[i];
        }
        cnt[M] ++;
    }
    a[1] = 0;
    a[2] = val[M];
    cnt[M] --;
    for (int i = 3; i < N; i += 2) {
        for (; !cnt[M]; M --);
        a[i] = val[M];
        a[i + 1] = a[2] - val[M];
        cnt[lower_bound(val + 1, val + 1 + M, a[i] - a[i + 1]) - val] --;
        for (int j = 1; j < i; j ++) {
            cnt[lower_bound(val + 1, val + 1 + M, abs(a[i] - a[j])) - val] --;
            cnt[lower_bound(val + 1, val + 1 + M, abs(a[i + 1] - a[j])) - val] --;
        }
    }
    if (N & 1) {
        a[N] = a[2] >> 1;
    }
    sort(a + 1, a + 1 + N);
    for (int i = 1; i <= N; i ++) {
        printf("%d\n", a[i]);
    }
    return 0;
}