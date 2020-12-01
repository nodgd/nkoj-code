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
const int MAX_M = 6000000 + 5;

int N, Op;
int A, a[MAX_N];
int K, al[32], av[32];
int M;
struct Section {
    int l, r, v;
} b[MAX_M];


int main() {
    N = read_int();
    Op = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        for (; 1 << A <= a[i]; A ++);
    }
    for (int i = 1; i <= N; i ++) {
        K ++, al[K] = i, av[K] = -1;
        int k = 0;
        for (int j = 1; j <= K; j ++) {
            if (j == K || (av[j] & a[i]) != (av[j + 1] & a[i])) {
                if ((av[j] & a[i]) != av[j]) {
                    b[++ M] = (Section) {al[j], i, av[j] & a[i]};
                }
                k ++, al[k] = al[j], av[k] = av[j] & a[i];
            }
        }
        K = k;
    }
    // for (int i = 1; i <= M; i ++) {
    //     printf("(%d,%d,%d)\n", b[i].l, b[i].r, b[i].v);
    // }
    




    return 0;
}