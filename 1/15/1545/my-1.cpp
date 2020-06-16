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

const int MAX_N = 100000 + 5;

int N, a[MAX_N][2], b[MAX_N];

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i][0] = read_int();
        a[i][1] = read_int();
        b[i] = i;
    }
    sort(b + 1, b + 1 + N, [&] (int i, int j) {
        return a[i][1] > a[j][1];
    });
    int n = 1, x = a[b[1]][0];
    for (; n < N && x <= a[b[n + 1]][1]; x = min(x, a[b[++ n]][0]));
    sort(b + 1, b + 1 + n);
    for (int i = 1; i <= n; i ++) {
        printf("%d\n", b[i]);
    }
    return 0;
}