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

const int MAX_N = 1 << 18 | 5;

int N, P, S;
int f[MAX_N], s[MAX_N];
int g[MAX_N];

int main() {
    N = read_int();
    P = read_int();
    f[0] = 1;
    for (int i = 1; i <= N; i ++) {
        f[i] = read_int();
    }
    for (int a = 1; a <= N; a ++) {
        if (f[a]) {
            S ++;
            s[a] = 1;
            for (int j = N; j >= a; j --) {
                f[j] -= f[j - a];
                f[j] += f[j] < 0 ? P : 0;
            }
        }
    }
    printf("%d\n", S);
    for (int a = 1, k; a <= N; a ++) {
        if (s[a]) {
            if (k ++) {
                printf(" ");
            }
            printf("%d", a);
        }
    }
    printf("\n");
    return 0;
}