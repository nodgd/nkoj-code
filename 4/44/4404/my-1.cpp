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

const int MAX_N = 300000 + 5;

int N, M;
int fath[MAX_N], ans[MAX_N];

int get_fath(int i) {
    return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N + 1; i ++) {
        fath[i] = i;
    }
    while (M --) {
        int l = read_int();
        int r = read_int();
        int x = read_int();
        for (; (l = get_fath(l)) <= r; l ++) {
            if (l != x) {
                ans[l] = x;
                fath[l] = l + 1;
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", ans[i], i < N ? ' ' : '\n');
    }
    return 0;
}