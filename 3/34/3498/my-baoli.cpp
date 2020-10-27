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

int N;
struct Node {
    int a, b, c, d, f;
} a[MAX_N];

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i].a = read_int();
        a[i].b = read_int();
        a[i].c = read_int();
        a[i].d = read_int();
    }
    for (int i = 1; i <= N; i ++) {
        register int ai = a[i].a, bi = a[i].b, ci = a[i].c, di = a[i].d;
        register int f = 0;
        for (register Node* aj = a + N; aj != a; aj --) {
            f += aj->a < ai && aj->b < bi && aj->c < ci && aj->d < di;
        }
        printf("%d\n", f);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}