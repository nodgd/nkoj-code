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

typedef long long i64;

const int MAX_N = 15 + 5;

int N;
int ac[MAX_N], ap[MAX_N], al[MAX_N];

int exgcd(int a, int b, int &x, int &y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    } else {
        int d = exgcd(b, a % b, y, x);
        y -= a / b * x;
        return d;
    }
}

bool check(int M) {
    // printf("M = %d\n", M);
    for (int i = 1; i <= N; i ++) {
        for (int j = i + 1; j <= N; j ++) {
            int p = ap[i] - ap[j];
            p = (p % M + M) % M;
            int c = ac[j] - ac[i];
            c = (c % M + M) % M;
            // printf("i=%d,j=%d,p=%d,c=%d\n", i, j, p, c);
            int x, y, d;
            d = exgcd(p, M, x, y);
            if (c % d == 0) {
                x = (x * (c / d) % (M / d) + M / d) % (M / d);
                // printf("    x = %d\n", x);
                if (x <= min(al[i], al[j])) {
                    return false;
                }
            }
        }
    }
    return true;
}

int main() {
    N = read_int();
    int M = 1;
    for (int i = 1; i <= N; i ++) {
        ac[i] = read_int();
        ap[i] = read_int();
        al[i] = read_int();
        M = max(M, ac[i]);
    }
    for (; M <= 1000000 && !check(M); M ++);
    printf("%d\n", M);
    return 0;
}