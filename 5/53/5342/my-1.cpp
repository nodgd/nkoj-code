#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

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

const int MAX_N = 1000000 + 5;

int N;
int a[MAX_N], ma[MAX_N];
int s[MAX_N], s_top;

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    for (int i = N; i >= 1; i --) {
        ma[i] = max(ma[i + 1], a[i]);
    }
    for (int i = 1; i <= N; i ++) {
        while (s_top && s[s_top] > ma[i]) {
            printf("%d ", s[s_top --]);
        }
        s[++ s_top] = a[i];
    }
    while (s_top) {
        printf("%d ", s[s_top --]);
    }
    printf("\n");
    return 0;
}